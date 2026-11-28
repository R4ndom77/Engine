#include "Scripting/ScriptHost.h"

#include <nethost.h>
#include <coreclr_delegates.h>
#include <dlfcn.h>
#include <hostfxr.h>
#include <format>
#include <stdexcept>
#include <cstdint>

namespace Engine {

namespace {
    struct HostFxr {
        hostfxr_initialize_for_runtime_config_fn initFptr;
        hostfxr_get_runtime_delegate_fn getDelegateFptr;
        hostfxr_close_fn closeFptr;
    };

    void *OpenLibrary(const char_t *path) {
        void *h = dlopen(path, RTLD_LAZY | RTLD_LOCAL);
        if (h == nullptr) {
            throw std::runtime_error(std::format("Load library failed: {}", dlerror()));
        }
        return h;
    }
    void *GetExport(void *h, const char *name) {
        void *f = dlsym(h, name);
        if (f == nullptr) {
            throw std::runtime_error(std::format("Get export failed: {}", dlerror()));
        }
        return f;
    }

    HostFxr LoadHostfxr() {
        HostFxr init{};

        char_t buffer[4096];
        size_t buffer_size = sizeof(buffer) / sizeof(char_t);
        int rc = get_hostfxr_path(buffer, &buffer_size, nullptr);
        if (rc < 0) {
            throw std::runtime_error(std::format("Failed to get hostfxr path: {:#x}", static_cast<uint32_t>(rc)));
        }

        void *lib = OpenLibrary(buffer);
        init.initFptr = reinterpret_cast<hostfxr_initialize_for_runtime_config_fn>(GetExport(lib, "hostfxr_initialize_for_runtime_config"));
        init.getDelegateFptr = reinterpret_cast<hostfxr_get_runtime_delegate_fn>(GetExport(lib, "hostfxr_get_runtime_delegate"));
        init.closeFptr = reinterpret_cast<hostfxr_close_fn>(GetExport(lib, "hostfxr_close"));

        return init;
    }

    load_assembly_and_get_function_pointer_fn GetDotnetLoadAssembly(const char_t *config_path, const HostFxr &init) {
        void *load_assembly_and_get_function_pointer = nullptr;
        hostfxr_handle cxt = nullptr;
        int rc = init.initFptr(config_path, nullptr, &cxt);
        if (rc < 0 || cxt == nullptr) {
            throw std::runtime_error(std::format("Init failed: {:#x}", static_cast<uint32_t>(rc)));
        }

        rc = init.getDelegateFptr(
            cxt,
            hdt_load_assembly_and_get_function_pointer,
            &load_assembly_and_get_function_pointer);
        init.closeFptr(cxt);
        if (rc < 0 || load_assembly_and_get_function_pointer == nullptr)
            throw std::runtime_error(std::format("Get delegate failed: {:#x}", static_cast<uint32_t>(rc)));

        return reinterpret_cast<load_assembly_and_get_function_pointer_fn>(load_assembly_and_get_function_pointer);
    }
}

void* ScriptHost::GetFunctionPointer(const char *typeName, const char *methodName) const {
    const auto loadAssembly = reinterpret_cast<load_assembly_and_get_function_pointer_fn>(m_LoadAssembly);

    void* function = nullptr;
    const int rc = loadAssembly(
        m_AssemblyPath.c_str(),
        typeName,
        methodName,
        UNMANAGEDCALLERSONLY_METHOD,
        nullptr,
        &function);

    if (rc < 0) {
        throw std::runtime_error(std::format("Failed to get '{}' method '{}': {:#x}",typeName, methodName, static_cast<uint32_t>(rc)));
    }

    return function;
}

ScriptHost::ScriptHost(const std::filesystem::path& assemblyPath) : m_AssemblyPath(assemblyPath) {
    HostFxr init = LoadHostfxr();

    std::filesystem::path path = m_AssemblyPath;
    path.replace_extension(".runtimeconfig.json");
    m_LoadAssembly = reinterpret_cast<void*>(GetDotnetLoadAssembly(path.c_str(), init));
}

}

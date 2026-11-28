#pragma once

#include <filesystem>

namespace Engine {

class ScriptHost {
public:
    explicit ScriptHost(const std::filesystem::path& assemblyPath);

    template<typename Fn>
    [[nodiscard]] Fn GetFunction(const char* typeName, const char* methodName) const {
        return reinterpret_cast<Fn>(GetFunctionPointer(typeName, methodName));
    }

private:
    [[nodiscard]] void* GetFunctionPointer(const char* typeName, const char* methodName) const;

    std::filesystem::path m_AssemblyPath;
    void* m_LoadAssembly = nullptr;
};
}

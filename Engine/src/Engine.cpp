#include "Engine/Engine.h"

#include <GLFW/glfw3.h>
#include <vector>
#include <chrono>
#include <filesystem>
#include <algorithm>

#include "Math/Vector.h"
#include "Engine/Log.h"
#include "Engine/Renderer.h"
#include "Engine/Window.h"
#include "Bindings/NativeApi.h"
#include "Engine/Global.h"
#include "Engine/Mesh.h"
#include "Platform/FileSystem.h"
#include "Scripting/ScriptHost.h"

namespace Engine {

static void ErrorCallback(int error, const char* description)
{
    ENGINE_ERROR("GLFW Error:  {}", description);
}

int Run() {
    ENGINE_INFO("Starting Engine!");

    glfwSetErrorCallback(ErrorCallback);
    if (!glfwInit()) {
        ENGINE_CRITICAL("Failed to initialize GLFW!");
        return 1;
    }

    try {
        std::unique_ptr<Window> window = Window::Create({.Width = 800, .Height = 600, .Title = "Engine"});

        Renderer renderer(*window);
        Global::s_Renderer = &renderer;
        renderer.Init();

        const Binding::NativeApi api = Binding::CreateNativeApi();

        using InitFn   = int32_t(*)(const Binding::NativeApi*, const char*);
        using UpdateFn = void(*)(float);

        const std::filesystem::path exeDir = FileSystem::GetExecutableDir();
        const std::filesystem::path scriptCorePath = exeDir / "Engine.ScriptCore.dll";
        const std::filesystem::path gamePath = exeDir / "Sandbox.dll";

        ScriptHost scripts{scriptCorePath};
        const auto init = scripts.GetFunction<InitFn>("Engine.Internal.Bootstrap, Engine.ScriptCore", "Init");
        const auto update = scripts.GetFunction<UpdateFn>("Engine.Internal.Bootstrap, Engine.ScriptCore", "Update");

        if (int32_t result = init(&api, gamePath.c_str()); result != 0) {
            ENGINE_CRITICAL("Failed to initialize C#!");
            glfwTerminate();
            return 1;
        }

        using Clock = std::chrono::steady_clock;
        Clock::time_point previous = Clock::now();

        while (!window->ShouldClose()) {
            Window::FrameBufferSize size = window->GetFramebufferSize();

            if (size.Width == 0 || size.Height == 0) {
                window->WaitEvents();
            }
            else {
                window->PollEvents();
            }

            const Clock::time_point now = Clock::now();
            const std::chrono::duration<float> deltaTime = now - previous;
            previous = now;

            update(std::min(deltaTime.count(), 1.0f));
            renderer.DrawFrame();
        }
    }
    catch (const std::exception &e) {
        ENGINE_CRITICAL("Error: {}", e.what());
    }

    glfwTerminate();
    return 0;
}

}

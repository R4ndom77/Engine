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
#include "Engine/Mesh.h"
#include "Platform/FileSystem.h"
#include "Scripting/ScriptHost.h"

namespace Engine {

const std::vector<Vertex> vertices = {
    {{-0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}},
    {{0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},
    {{0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}},
    {{-0.5f, 0.5f}, {1.0f, 1.0f, 1.0f}}
};

const std::vector<Vertex> vertices2 = {
    {{0.0, -0.5}, {1.0f, 0.0f, 0.0f}},
    {{0.5, 0.5}, {0.0f, 1.0f, 0.0f}},
    {{-0.5, 0.5}, {0.0f, 0.0f, 1.0f}}
};

const std::vector<uint32_t> indices = {
    0, 1, 2, 2, 3, 0
};

const std::vector<uint32_t> indices2 = {
    0, 1, 2
};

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

        Renderer renderer = {*window};
        renderer.Init();

        Math::Vec2 Vector{1.0f, 2.0f};
        ENGINE_DEBUG("x={}", Vector.x);

        //Loading C#
        const Binding::NativeApi api = Binding::CreateNativeApi();

        using InitFn   = int32_t(*)(const Binding::NativeApi*, const char*);
        using UpdateFn = void(*)(float);

        const std::filesystem::path exeDir = FileSystem::GetExecutableDir();
        const std::filesystem::path scriptCorePath = exeDir / "Engine.ScriptCore.dll";
        const std::filesystem::path gamePath = exeDir / "Sandbox.dll";

        ScriptHost scripts{scriptCorePath};
        const InitFn init = scripts.GetFunction<InitFn>("Engine.Bootstrap, Engine.ScriptCore", "Init");
        const UpdateFn update = scripts.GetFunction<UpdateFn>("Engine.Bootstrap, Engine.ScriptCore", "Update");

        if (int32_t result = init(&api, gamePath.c_str()); result != 0) {
            ENGINE_CRITICAL("Failed to initialize C#!");
            glfwTerminate();
            return 1;
        }
        // --

        MeshHandle handle = renderer.CreateMesh(vertices, indices);

        bool square = true;
        uint32_t counter = 0;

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

            if (counter == 10000) {
                counter = 0;
                renderer.DestroyMesh(handle);
                if (square) {
                    handle = renderer.CreateMesh(vertices2, indices2);
                    square = false;
                }
                else {
                    handle = renderer.CreateMesh(vertices, indices);
                    square = true;
                }
            }
            counter++;

            const Clock::time_point now = Clock::now();
            const std::chrono::duration<float> deltaTime = now - previous;
            previous = now;

            update(std::min(deltaTime.count(), 1.0f));

            renderer.DrawMesh(handle);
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

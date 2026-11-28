#include "Engine/Engine.h"

#include <GLFW/glfw3.h>
#include <vector>

#include "Math/Vector.h"
#include "Engine/Log.h"
#include "Renderer/Renderer.h"
#include "Platform/Window.h"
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
        ScriptHost scripts{FileSystem::GetExecutableDir() / "Sandbox.dll"};
        using Fn = void(*)();
        const Fn init = scripts.GetFunction<Fn>("Sandbox.Game, Sandbox", "Init");

        init();
        // --

        MeshHandle handle = renderer.CreateMesh(vertices, indices);

        bool square = true;
        uint32_t counter = 0;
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

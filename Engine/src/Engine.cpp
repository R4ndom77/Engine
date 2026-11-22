#include "Engine/Engine.h"

#include <GLFW/glfw3.h>

#include "Math/Vector.h"
#include "Engine/Log.h"
#include "Renderer/Renderer.h"
#include "Platform/Window.h"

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

        Renderer renderer = {*window};
        renderer.Init();

        Math::Vec2 Vector{1.0f, 2.0f};
        ENGINE_DEBUG("x={}", Vector.x);

        while (!window->ShouldClose()) {
            Window::FrameBufferSize size = window->GetFramebufferSize();

            if (size.Width == 0 || size.Height == 0) {
                window->WaitEvents();
            }
            else {
                window->PollEvents();
            }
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

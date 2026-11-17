#include "Engine/Engine.h"

#include <GLFW/glfw3.h>

#include "Math/Vector.h"
#include "Engine/Log.h"
#include "Renderer/Renderer.h"
#include "Platform/Window.h"

namespace Engine {

//Temp
Renderer *renderer = nullptr;

static void ErrorCallback(int error, const char* description)
{
    ENGINE_ERROR("GLFW Error:  {}", description);
}

static void FramebufferResizeCallback(GLFWwindow* window, int width, int height)
{
    renderer->SetFrameBufferResized(true);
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
        glfwSetFramebufferSizeCallback(static_cast<GLFWwindow*>(window->GetHandle()), FramebufferResizeCallback);

        renderer = new Renderer(*window);
        renderer->Init();

        Math::Vec2 Vector{1.0f, 2.0f};
        ENGINE_DEBUG("x={}", Vector.x);

        bool first = true;
        while (!glfwWindowShouldClose(static_cast<GLFWwindow*>(window->GetHandle()))) {
            glfwPollEvents();
            renderer->DrawFrame();

            //Prevent WM from overriding window size
            if (first) {
                glfwSetWindowSize(static_cast<GLFWwindow*>(window->GetHandle()), 800, 600);
                first = false;
            }
        }
        renderer->Shutdown();
        delete renderer;
    }
    catch (const std::exception &e) {
        ENGINE_CRITICAL("Error: {}", e.what());
    }

    glfwTerminate();
    return 0;
}

}

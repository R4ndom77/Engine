#include "Engine/Engine.h"

#include <GLFW/glfw3.h>

#include "Math/Vector.h"
#include "Engine/Log.h"
#include "Engine/Renderer.h"
#include "Engine/Window.h"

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

    {
        Window window(800, 600, "Engine");
        glfwSetFramebufferSizeCallback(window.GetHandle(), FramebufferResizeCallback);

        renderer = new Renderer(window);
        renderer->Init();

        Math::Vec2 Vector{1.0f, 2.0f};
        ENGINE_DEBUG("x={}", Vector.x);

        bool first = true;
        while (!glfwWindowShouldClose(window.GetHandle())) {
            glfwPollEvents();
            renderer->DrawFrame();

            //Prevent WM from overriding window size
            if (first) {
                glfwSetWindowSize(window.GetHandle(), 800, 600);
                first = false;
            }
        }
        renderer->Shutdown();
        delete renderer;
    }

    glfwTerminate();
    return 0;
}

}

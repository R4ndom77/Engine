#include "Engine/Engine.h"

#include <GLFW/glfw3.h>

#include "Math/Vector.h"
#include "Engine/Log.h"
#include "Engine/Window.h"

namespace Engine {

//Temp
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

    {
        Window window(500, 500, "Engine");
        glfwMakeContextCurrent(window.GetHandle());

        Math::Vec2 Vector{1.0f, 2.0f};
        ENGINE_DEBUG("x={}", Vector.x);

        while (!glfwWindowShouldClose(window.GetHandle())) {
            glfwPollEvents();
            glfwSwapBuffers(window.GetHandle());
        }
    }

    glfwTerminate();
    return 0;
}

}

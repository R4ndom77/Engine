#include "Engine/Window.h"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "Engine/Log.h"

namespace Engine {

Window::Window(int width, int height, std::string name) {
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    glfwWindowHintString(GLFW_WAYLAND_APP_ID, "engine");
    m_Window = glfwCreateWindow(width, height, name.c_str(), nullptr, nullptr);

    if (!m_Window) {
        ENGINE_ERROR("Failed to create GLFW window");
    }
}

Window::~Window() {
    glfwDestroyWindow(m_Window);
}

}

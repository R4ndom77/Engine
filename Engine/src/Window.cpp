#include "Engine/Window.h"

#include <GLFW/glfw3.h>

#include "Engine/Log.h"

namespace Engine {

Window::Window(int width, int height, std::string name) {
    m_Window = glfwCreateWindow(width, height, name.c_str(), nullptr, nullptr);

    if (!m_Window) {
        ENGINE_ERROR("Failed to create GLFW window");
    }
}

Window::~Window() {
    glfwDestroyWindow(m_Window);
}

}

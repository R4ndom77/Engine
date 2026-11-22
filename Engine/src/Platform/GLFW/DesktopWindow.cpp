#include "DesktopWindow.h"

#define GLFW_INCLUDE_VULKAN
#include <fmt/base.h>
#include <GLFW/glfw3.h>

#include "Engine/Log.h"

namespace Engine {

DesktopWindow::DesktopWindow(const WindowAttributes& attributes) {
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    glfwWindowHintString(GLFW_WAYLAND_APP_ID, "engine");
    m_Window = glfwCreateWindow(attributes.Width, attributes.Height, attributes.Title.c_str(), nullptr, nullptr);

    if (!m_Window) {
        ENGINE_ERROR("Failed to create GLFW window");
    }
}

DesktopWindow::~DesktopWindow() {
    glfwDestroyWindow(m_Window);
}

Window::FrameBufferSize DesktopWindow::GetFramebufferSize() const {
    int width, height;
    glfwGetFramebufferSize(m_Window, &width, &height);
    return {.Width = static_cast<uint32_t>(width), .Height = static_cast<uint32_t>(height) };
}

bool DesktopWindow::ShouldClose() const {
    return glfwWindowShouldClose(m_Window);
}

void DesktopWindow::PollEvents() {
    glfwPollEvents();
}

void DesktopWindow::WaitEvents() {
    glfwWaitEvents();
}
}

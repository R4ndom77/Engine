#pragma once

#include "Platform/Window.h"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

namespace Engine {

class DesktopWindow : public Window {
public:
    DesktopWindow(const WindowAttributes& attributes);
    ~DesktopWindow() override;

    void GetFramebufferSize(int &width, int &height) override;
    bool ShouldClose() override;

    void* GetHandle() const override { return m_Window; }
private:
    GLFWwindow* m_Window = nullptr;
};

}

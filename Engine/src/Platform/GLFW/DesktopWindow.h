#pragma once

#include "../../../include/Engine/Window.h"

#include <GLFW/glfw3.h>

namespace Engine {

class DesktopWindow : public Window {
public:
    DesktopWindow(const WindowAttributes& attributes);
    ~DesktopWindow() override;

    [[nodiscard]] FrameBufferSize GetFramebufferSize() const override;
    [[nodiscard]] bool ShouldClose() const override;
    void PollEvents() override;
    void WaitEvents() override;

    void* GetHandle() const override { return m_Window; }
private:
    GLFWwindow* m_Window = nullptr;
};

}

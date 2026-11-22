#pragma once

#include <cstdint>
#include <memory>

#include "Platform/Window.h"

namespace Engine {

class Renderer {
public:
    Renderer(Window& window);
    ~Renderer();

    void Init();
    void DrawFrame();
private:
    struct Impl;
    std::unique_ptr<Impl> m_Impl;
    Window& m_Window;

    static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

    void CreateGraphicsPipeline();
    void CreateVertexBuffer();
    void CreateIndexBuffer();

    void RecreateSwapchain(Window::FrameBufferSize size);

    void RecordCommandBuffer(uint32_t imageIndex);
};

}

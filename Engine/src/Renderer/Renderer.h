#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "../Platform/Window.h"
#include "Math/Vector.h"

namespace Engine {

class Renderer {
public:
    Renderer(Window& window);
    ~Renderer();

    void Init();
    void DrawFrame();
    void Shutdown();

    void SetFrameBufferResized(bool frameBufferResized);
private:
    struct Impl;
    std::unique_ptr<Impl> m_Impl;
    Window& m_Window;

    static constexpr int MAX_FRAMES_IN_FLIGHT = 2;

    void CreateInstance();
    std::vector<const char *> GetRequiredInstanceExtensions();
    void SetupDebugMessenger();
    void PickPhysicalDevice();
    void CreateLogicalDevice();
    void CreateSurface();
    void CreateSwapChain();
    void CreateImageViews();
    void CreateCommandPool();
    void CreateCommandBuffers();
    void CreateGraphicsPipeline();
    void CreateSyncObjects();
    void CreateVertexBuffer();
    void CreateIndexBuffer();

    void RecreateSwapChain();
    void CleanupSwapChain();

    void RecordCommandBuffer(uint32_t imageIndex);
};

}

#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "Engine/Window.h"

namespace Engine {

class Renderer {
public:
    Renderer(Window& window);
    ~Renderer();

    void Init();
    void DrawFrame();
    void Shutdown();
private:
    struct Impl;
    std::unique_ptr<Impl> m_Impl;
    Window& m_Window;

    void CreateInstance();
    std::vector<const char *> GetRequiredInstanceExtensions();
    void SetupDebugMessenger();
    void PickPhysicalDevice();
    void CreateLogicalDevice();
    void CreateSurface();
    void CreateSwapChain();
    void CreateImageViews();
    void CreateCommandPool();
    void CreateCommandBuffer();
    void CreateGraphicsPipeline();
    void CreateSyncObjects();

    void RecordCommandBuffer(uint32_t imageIndex);
};

}

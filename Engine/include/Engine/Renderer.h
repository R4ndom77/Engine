#pragma once

#include <cstdint>
#include <memory>
#include <span>

#include "Engine/Mesh.h"
#include "Window.h"

namespace Engine {

class Renderer {
public:
    Renderer(Window& window);
    ~Renderer();

    void Init();
    void DrawFrame();

    bool IsValid(MeshHandle mesh) const;
    [[nodiscard]] MeshHandle CreateMesh(std::span<const Vertex> vertices, std::span<const uint32_t> indices);
    void DestroyMesh(MeshHandle handle);
    void DrawMesh(MeshHandle mesh);
private:
    struct Impl;
    std::unique_ptr<Impl> m_Impl;
    Window& m_Window;

    static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

    void CreateGraphicsPipeline();

    void RecreateSwapchain(Window::FrameBufferSize size);

    void RecordCommandBuffer(uint32_t imageIndex, std::span<const MeshHandle> drawList);
};

}

#include "Engine/Renderer.h"

#include <memory>
#include <fstream>
#include <filesystem>
#include <vulkan/vulkan_raii.hpp>

#include "Core/Assert.h"
#include "Core/ResourcePool.h"
#include "Vulkan/VulkanInstance.h"
#include "Vulkan/VulkanSurface.h"
#include "Vulkan/VulkanDevice.h"
#include "Vulkan/VulkanBuffer.h"
#include "Vulkan/VulkanFrame.h"
#include "Vulkan/VulkanSwapchain.h"
#include "Vulkan/VulkanMesh.h"
#include "Vulkan/VulkanPipeline.h"
#include "Engine/Mesh.h"
#include "Engine/Window.h"
#include "Platform/FileSystem.h"

namespace Engine {

static vk::Extent2D ToExtent2D(Window::FrameBufferSize frameBufferSize) {
    return {.width = frameBufferSize.Width, .height = frameBufferSize.Height};
}

struct Renderer::Impl {
    explicit Impl(Window& window)
        : vulkanSurface(vulkanInstance.GetHandle(), window),
          vulkanDevice(vulkanInstance, vulkanSurface),
          vulkanSwapchain(vulkanDevice, vulkanSurface, ToExtent2D(window.GetFramebufferSize())),
          vulkanPipeline(vulkanDevice, {.shaderPath = FileSystem::GetExecutableDir() / "shaders" / "Triangle.spv", .colorFormat = vulkanSwapchain.GetSurfaceFormat().format}),
          previousFramebufferSize(window.GetFramebufferSize()) {

        for (uint32_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i) {
            vulkanFrames.emplace_back(vulkanDevice);
        }
    }

    VulkanInstance vulkanInstance;
    VulkanSurface vulkanSurface;
    VulkanDevice vulkanDevice;
    VulkanSwapchain vulkanSwapchain;
    std::vector<VulkanFrame> vulkanFrames;

    VulkanPipeline vulkanPipeline;

    ResourcePool<VulkanMesh, MeshTag> meshes;
    std::vector<MeshHandle> drawList;

    std::vector<VulkanMesh> pendingForDestruction;

    uint32_t frameIndex = 0;
    Window::FrameBufferSize previousFramebufferSize;

    VulkanFrame& GetCurrentFrame() { return vulkanFrames[frameIndex]; }
    void AdvanceFrame() { frameIndex = (frameIndex + 1) % MAX_FRAMES_IN_FLIGHT; }
};

Renderer::Renderer(Window& window) : m_Impl(std::make_unique<Impl>(window)), m_Window(window) {}

Renderer::~Renderer() {
    m_Impl->vulkanDevice.WaitIdle();
}

void Renderer::RecreateSwapchain(const Window::FrameBufferSize size) {
    m_Impl->vulkanSwapchain.Recreate({.width = size.Width, .height = size.Height});
    m_Impl->previousFramebufferSize = size;
}

void Renderer::DrawFrame() {
    std::vector<MeshHandle> drawList = std::exchange(m_Impl->drawList, {});
    Window::FrameBufferSize size = m_Window.GetFramebufferSize();
    if (size.Width == 0 || size.Height == 0) { return; }
    if (m_Impl->previousFramebufferSize.Width != size.Width || m_Impl->previousFramebufferSize.Height != size.Height) {
        RecreateSwapchain(size);
    }

    VulkanFrame& frame = m_Impl->GetCurrentFrame();

    frame.BeginFrame(m_Impl->vulkanDevice);

    std::optional<uint32_t> optionalImageIndex = m_Impl->vulkanSwapchain.AcquireNextImage(frame.GetImageAvailable());

    if (optionalImageIndex == std::nullopt)
    {
        RecreateSwapchain(size);
        return;
    }
    uint32_t imageIndex = optionalImageIndex.value();

    frame.ResetFence(m_Impl->vulkanDevice);

    RecordCommandBuffer(imageIndex, drawList);

    frame.Submit(m_Impl->vulkanDevice.GetGraphicsQueue(), m_Impl->vulkanSwapchain.GetRenderFinishedSemaphore(imageIndex));

    if (!m_Impl->vulkanSwapchain.Present(imageIndex))
    {
        RecreateSwapchain(size);
    }

    frame.DeferDeletion(std::move(m_Impl->pendingForDestruction));

    m_Impl->AdvanceFrame();
}

MeshHandle Renderer::CreateMesh(std::span<const Vertex> vertices, std::span<const uint32_t> indices) {
    ENGINE_ASSERT(indices.size() % 3 == 0 && !indices.empty(), "Index buffer size must be a multiple of 3 and not empty!");

    VulkanBuffer vertexBuffer(VulkanBuffer::CreateWithData(m_Impl->vulkanDevice, std::as_bytes(vertices), vk::BufferUsageFlagBits::eVertexBuffer));
    VulkanBuffer indexBuffer(VulkanBuffer::CreateWithData(m_Impl->vulkanDevice, std::as_bytes(indices), vk::BufferUsageFlagBits::eIndexBuffer));

    VulkanMesh mesh(std::move(vertexBuffer), std::move(indexBuffer), static_cast<uint32_t>(indices.size()));
    return m_Impl->meshes.Create(std::move(mesh));
}

void Renderer::DestroyMesh(MeshHandle handle) {
    std::optional<VulkanMesh> mesh = m_Impl->meshes.Take(handle);
    if (!mesh.has_value()) {
        ENGINE_ASSERT(mesh.has_value(), "Failed to find mesh!");
        return;
    }

    m_Impl->pendingForDestruction.emplace_back(std::move(mesh.value()));
}

void Renderer::DrawMesh(MeshHandle mesh) {
    m_Impl->drawList.push_back(mesh);
}

bool Renderer::IsValid(const MeshHandle mesh) const {
    return m_Impl->meshes.IsValid(mesh);
}

static void TransitionImageLayout(
        vk::ImageLayout         old_layout,
        vk::ImageLayout         new_layout,
        vk::AccessFlags2        src_access_mask,
        vk::AccessFlags2        dst_access_mask,
        vk::PipelineStageFlags2 src_stage_mask,
        vk::PipelineStageFlags2 dst_stage_mask,
        const vk::Image &swapChainImage,
        const vk::raii::CommandBuffer  &commandBuffer) {
    vk::ImageMemoryBarrier2 barrier = {
        .srcStageMask        = src_stage_mask,
        .srcAccessMask       = src_access_mask,
        .dstStageMask        = dst_stage_mask,
        .dstAccessMask       = dst_access_mask,
        .oldLayout           = old_layout,
        .newLayout           = new_layout,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image               = swapChainImage,
        .subresourceRange    = {
            .aspectMask     = vk::ImageAspectFlagBits::eColor,
            .baseMipLevel   = 0,
            .levelCount     = 1,
            .baseArrayLayer = 0,
            .layerCount     = 1}};
    vk::DependencyInfo dependency_info = {
        .dependencyFlags         = {},
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers    = &barrier};
    commandBuffer.pipelineBarrier2(dependency_info);
}

void Renderer::RecordCommandBuffer(uint32_t imageIndex, std::span<const MeshHandle> drawList) {
    const VulkanFrame& frame = m_Impl->GetCurrentFrame();
    auto &commandBuffer = frame.GetCommandBuffer();
    commandBuffer.begin({});

    // Transition the image layout for rendering
    TransitionImageLayout(
        vk::ImageLayout::eUndefined,
        vk::ImageLayout::eColorAttachmentOptimal,
        {},
        vk::AccessFlagBits2::eColorAttachmentWrite,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        m_Impl->vulkanSwapchain.GetImage(imageIndex),
        commandBuffer
    );

    // Set up the color attachment
    vk::ClearValue clearColor = vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f);
    vk::RenderingAttachmentInfo attachmentInfo = {
        .imageView   = m_Impl->vulkanSwapchain.GetImageViews()[imageIndex],
        .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
        .loadOp      = vk::AttachmentLoadOp::eClear,
        .storeOp     = vk::AttachmentStoreOp::eStore,
        .clearValue  = clearColor};

    // Set up the rendering info
    vk::RenderingInfo renderingInfo = {
        .renderArea           = {.offset = {0, 0}, .extent = m_Impl->vulkanSwapchain.GetExtent()},
        .layerCount           = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments    = &attachmentInfo};

    // Begin rendering
    commandBuffer.beginRendering(renderingInfo);

    commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *m_Impl->vulkanPipeline.GetHandle());
    commandBuffer.setViewport(0, vk::Viewport(0.0f, 0.0f,
        static_cast<float>(m_Impl->vulkanSwapchain.GetExtent().width), static_cast<float>(m_Impl->vulkanSwapchain.GetExtent().height), 0.0f, 1.0f));
    commandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(0, 0), m_Impl->vulkanSwapchain.GetExtent()));

    for (const MeshHandle handle : drawList) {
        const VulkanMesh* mesh = m_Impl->meshes.Get(handle);
        if (mesh == nullptr) {
            ENGINE_ASSERT(mesh != nullptr, "Tried to draw null mesh");
            continue;
        }

        commandBuffer.bindVertexBuffers(0, *mesh->vertexBuffer.GetHandle(), {0});
        commandBuffer.bindIndexBuffer(*mesh->indexBuffer.GetHandle(), 0, vk::IndexType::eUint32);

        commandBuffer.drawIndexed(mesh->indexCount, 1, 0, 0, 0);
    }

    // End rendering
    commandBuffer.endRendering();

    // Transition the image layout for presentation
    TransitionImageLayout(
        vk::ImageLayout::eColorAttachmentOptimal,
        vk::ImageLayout::ePresentSrcKHR,
        vk::AccessFlagBits2::eColorAttachmentWrite,
        {},
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::PipelineStageFlagBits2::eBottomOfPipe,
        m_Impl->vulkanSwapchain.GetImage(imageIndex),
        commandBuffer
    );

    commandBuffer.end();
}

}

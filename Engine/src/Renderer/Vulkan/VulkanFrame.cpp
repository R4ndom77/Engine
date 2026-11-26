#include "VulkanFrame.h"


namespace Engine {

static vk::raii::CommandBuffer AllocateCommandBuffer(const VulkanDevice& device) {
    vk::CommandBufferAllocateInfo allocInfo{ .commandPool        = device.GetCommandPool(),
                                             .level              = vk::CommandBufferLevel::ePrimary,
                                             .commandBufferCount = 1 };
    return std::move(vk::raii::CommandBuffers(device.GetHandle(), allocInfo).front());
}

VulkanFrame::VulkanFrame(const VulkanDevice& device) :
    m_CommandBuffer(AllocateCommandBuffer(device)),
    m_ImageAvailable(device.GetHandle(), vk::SemaphoreCreateInfo()),
    m_InFlightFence(device.GetHandle(), vk::FenceCreateInfo{.flags = vk::FenceCreateFlagBits::eSignaled}) {}

void VulkanFrame::WaitForFence(const VulkanDevice& device) const {
    if (const auto fenceResult = device.GetHandle().waitForFences(*m_InFlightFence, vk::True, UINT64_MAX); fenceResult != vk::Result::eSuccess)
    {
        throw std::runtime_error("failed to wait for fence!");
    }
}

void VulkanFrame::ResetFence(const VulkanDevice &device) const {
    device.GetHandle().resetFences(*m_InFlightFence);
}

void VulkanFrame::Submit(const vk::raii::Queue &queue, const vk::raii::Semaphore &signal) const {
    vk::PipelineStageFlags waitDestinationStageMask( vk::PipelineStageFlagBits::eColorAttachmentOutput );
    const vk::SubmitInfo   submitInfo{.waitSemaphoreCount   = 1,
                                      .pWaitSemaphores      = &*m_ImageAvailable,
                                      .pWaitDstStageMask    = &waitDestinationStageMask,
                                      .commandBufferCount   = 1,
                                      .pCommandBuffers      = &*m_CommandBuffer,
                                      .signalSemaphoreCount = 1,
                                      .pSignalSemaphores    = &*signal};

    queue.submit(submitInfo, *m_InFlightFence);
}

void VulkanFrame::BeginFrame(const VulkanDevice &device) {
    WaitForFence(device);
    m_DeletionQueue.clear();
}

void VulkanFrame::DeferDeletion(std::vector<VulkanMesh> &&meshes) {
    m_DeletionQueue.insert(m_DeletionQueue.end(), std::make_move_iterator(meshes.begin()), std::make_move_iterator(meshes.end()));
    meshes.clear();
}

}

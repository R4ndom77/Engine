#pragma once

#include <vulkan/vulkan_raii.hpp>
#include <vector>

#include "VulkanDevice.h"
#include "VulkanMesh.h"

namespace Engine {
class VulkanFrame {
public:
    explicit VulkanFrame(const VulkanDevice& device);

    void WaitForFence(const VulkanDevice& device) const;
    void ResetFence(const VulkanDevice& device) const;
    void Submit(const vk::raii::Queue& queue, const vk::raii::Semaphore& signal) const;

    [[nodiscard]] const vk::raii::CommandBuffer& GetCommandBuffer() const { return m_CommandBuffer; }
    [[nodiscard]] const vk::raii::Semaphore& GetImageAvailable() const { return m_ImageAvailable; }

    void BeginFrame(const VulkanDevice& device);
    void DeferDeletion(std::vector<VulkanMesh>&& meshes);
private:
    vk::raii::CommandBuffer m_CommandBuffer;
    vk::raii::Semaphore m_ImageAvailable;
    vk::raii::Fence m_InFlightFence;

    std::vector<VulkanMesh> m_DeletionQueue;
};
}

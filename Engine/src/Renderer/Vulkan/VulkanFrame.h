#pragma once

#include <vulkan/vulkan_raii.hpp>

#include "VulkanDevice.h"

namespace Engine {
class VulkanFrame {
public:
    explicit VulkanFrame(const VulkanDevice& device);

    void WaitForFence(const VulkanDevice& device) const;
    void ResetFence(const VulkanDevice& device) const;
    void Submit(const vk::raii::Queue& queue, const vk::raii::Semaphore& signal) const;

    [[nodiscard]] const vk::raii::CommandBuffer& GetCommandBuffer() const { return m_CommandBuffer; }
    [[nodiscard]] const vk::raii::Semaphore& GetImageAvailable() const { return m_ImageAvailable; }
private:
    vk::raii::CommandBuffer m_CommandBuffer;
    vk::raii::Semaphore m_ImageAvailable;
    vk::raii::Fence m_InFlightFence;
};
}

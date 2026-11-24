#pragma once

#include <vulkan/vulkan_raii.hpp>

#include "VulkanDevice.h"

namespace Engine {

class VulkanBuffer {
public:
    VulkanBuffer(const VulkanDevice& device, vk::DeviceSize size, vk::BufferUsageFlags usage, vk::MemoryPropertyFlags properties);

    static VulkanBuffer CreateWithData(const VulkanDevice& device, std::span<const std::byte> data, vk::BufferUsageFlags usage);

    [[nodiscard]] const vk::raii::Buffer& GetHandle() const { return m_Buffer; }
    [[nodiscard]] vk::DeviceSize GetSize() const { return m_Size; }
private:
    void Upload(std::span<const std::byte> data);
    void CopyFrom(const VulkanDevice& device, const VulkanBuffer& src);

    vk::raii::Buffer m_Buffer = nullptr;
    vk::raii::DeviceMemory m_Memory = nullptr;
    vk::DeviceSize m_Size = 0;
};

}

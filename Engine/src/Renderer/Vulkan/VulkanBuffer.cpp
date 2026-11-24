#include "VulkanBuffer.h"

#include "Core/Assert.h"

namespace Engine {

VulkanBuffer::VulkanBuffer(const VulkanDevice &device, vk::DeviceSize size, vk::BufferUsageFlags usage, vk::MemoryPropertyFlags properties) {
    m_Size = size;

    vk::BufferCreateInfo bufferInfo{.size = m_Size, .usage = usage, .sharingMode = vk::SharingMode::eExclusive};
    m_Buffer = vk::raii::Buffer(device.GetHandle(), bufferInfo);

    vk::MemoryRequirements memRequirements = m_Buffer.getMemoryRequirements();
    vk::MemoryAllocateInfo allocInfo{.allocationSize = memRequirements.size, .memoryTypeIndex = device.FindMemoryType(memRequirements.memoryTypeBits, properties)};
    m_Memory = vk::raii::DeviceMemory(device.GetHandle(), allocInfo);

    m_Buffer.bindMemory(*m_Memory, 0);
}

VulkanBuffer VulkanBuffer::CreateWithData(const VulkanDevice &device, std::span<const std::byte> data, vk::BufferUsageFlags usage) {
    VulkanBuffer staging(device, data.size(), vk::BufferUsageFlagBits::eTransferSrc,
                         vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

    staging.Upload(data);

    VulkanBuffer buffer(device, data.size(), usage | vk::BufferUsageFlagBits::eTransferDst,
                        vk::MemoryPropertyFlagBits::eDeviceLocal);

    buffer.CopyFrom(device, staging);

    return buffer;
}

void VulkanBuffer::Upload(std::span<const std::byte> data) {
    ENGINE_ASSERT(data.size() <= m_Size, "Data larger than size!");
    void *dataStaging = m_Memory.mapMemory(0, m_Size);
    memcpy(dataStaging, data.data(), data.size());
    m_Memory.unmapMemory();
}

void VulkanBuffer::CopyFrom(const VulkanDevice &device, const VulkanBuffer &src) {
    device.ImmediateSubmit([&](const vk::raii::CommandBuffer& cmd) {
        cmd.copyBuffer(*src.m_Buffer, *m_Buffer, vk::BufferCopy(0, 0, m_Size));
    });
}
}

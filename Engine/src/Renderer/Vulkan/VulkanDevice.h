#pragma once

#include <functional>
#include <vulkan/vulkan_raii.hpp>

#include "VulkanInstance.h"
#include "VulkanSurface.h"

namespace Engine {

class VulkanDevice {
public:
    VulkanDevice(const VulkanInstance& instance, const VulkanSurface& surface);

    [[nodiscard]] uint32_t FindMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties) const;
    void ImmediateSubmit(const std::function<void(const vk::raii::CommandBuffer&)>& record) const;
    void WaitIdle() const;

    vk::raii::Device& GetHandle() { return m_Device; }
    vk::raii::PhysicalDevice& GetPhysicalDevice() { return m_PhysicalDevice; }
    vk::raii::Queue& GetGraphicsQueue() { return m_GraphicsQueue; }
    uint32_t GetQueueIndex() { return m_QueueIndex; }
    vk::raii::CommandPool& GetCommandPool() { return m_CommandPool; }
private:
    void PickPhysicalDevice(const VulkanInstance& instance);
    static uint32_t EvaluateDevice(const vk::raii::PhysicalDevice &physicalDevice);
    void CreateLogicalDevice(const VulkanSurface& surface);
    void CreateCommandPool();

    vk::raii::PhysicalDevice m_PhysicalDevice = nullptr;
    vk::raii::Device m_Device = nullptr;
    uint32_t m_QueueIndex = ~0u;
    vk::raii::Queue m_GraphicsQueue = nullptr;
    vk::raii::CommandPool m_CommandPool = nullptr;
};

}

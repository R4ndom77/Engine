#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Engine {

class VulkanInstance {
public:
    VulkanInstance();

    [[nodiscard]] const vk::raii::Instance& GetHandle() const { return m_Instance; }
private:
    void CreateInstance();
    void SetupDebugMessenger();

    vk::raii::Context  m_Context;
    vk::raii::Instance m_Instance = nullptr;
    vk::raii::DebugUtilsMessengerEXT m_DebugMessenger = nullptr;
};

}

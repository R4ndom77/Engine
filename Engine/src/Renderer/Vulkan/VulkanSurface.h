#pragma once

#include <vulkan/vulkan_raii.hpp>
#include <span>

#include "../../../include/Engine/Window.h"

namespace Engine {

class VulkanSurface {
public:
    VulkanSurface(const vk::raii::Instance& instance, const Window& window);

    [[nodiscard]] const vk::raii::SurfaceKHR& GetHandle() const { return m_Surface; }

    static const std::span<const char* const> GetRequiredInstanceExtensions();
private:
    vk::raii::SurfaceKHR m_Surface = nullptr;
};

}

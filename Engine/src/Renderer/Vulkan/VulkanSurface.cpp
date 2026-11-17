#include "VulkanSurface.h"

#include <vulkan/vulkan_raii.hpp>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

namespace Engine {

VulkanSurface::VulkanSurface(const vk::raii::Instance& instance, const Window& window) {
    VkSurfaceKHR surface;
    if (glfwCreateWindowSurface(*instance, static_cast<GLFWwindow*>(window.GetHandle()), nullptr, &surface) != 0) {
        throw std::runtime_error("Failed to create window surface!");
    }
    m_Surface = vk::raii::SurfaceKHR(instance, surface);
}

const std::span<const char * const> VulkanSurface::GetRequiredInstanceExtensions() {
    uint32_t count = 0;
    const char** extensions = glfwGetRequiredInstanceExtensions(&count);
    if (!extensions) return {};
    return { extensions, count };
}

}

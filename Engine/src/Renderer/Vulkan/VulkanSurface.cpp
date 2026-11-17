#include "VulkanSurface.h"

#include <vulkan/vulkan_raii.hpp>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

namespace Engine {

const std::span<const char * const> VulkanSurface::GetRequiredInstanceExtensions() {
    uint32_t count = 0;
    const char** extensions = glfwGetRequiredInstanceExtensions(&count);
    if (!extensions) return {};
    return { extensions, count };
}

}

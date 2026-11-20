#pragma once

#include <vulkan/vulkan_raii.hpp>

#include "VulkanDevice.h"
#include "VulkanSurface.h"

namespace Engine {

class VulkanSwapchain {
public:
    VulkanSwapchain(VulkanDevice& device, VulkanSurface& surface, vk::Extent2D extent);

    void Recreate(vk::Extent2D extent);

    vk::raii::SwapchainKHR& GetHandle() { return m_Swapchain; }
    std::vector<vk::Image>& GetImages() { return m_SwapchainImages; }
    vk::SurfaceFormatKHR& GetSurfaceFormat() { return m_SwapchainSurfaceFormat; }
    vk::Extent2D& GetExtent() { return m_SwapchainExtent; }
    std::vector<vk::raii::ImageView>& GetImageViews() { return m_SwapchainImageViews; }
private:
    void Create(vk::Extent2D extent);
    void CleanupSwapChain();

    vk::raii::SwapchainKHR m_Swapchain = nullptr;
    std::vector<vk::Image> m_SwapchainImages;
    vk::SurfaceFormatKHR m_SwapchainSurfaceFormat;
    vk::Extent2D m_SwapchainExtent;
    std::vector<vk::raii::ImageView> m_SwapchainImageViews;

    VulkanDevice& m_Device;
    VulkanSurface& m_Surface;
};

}

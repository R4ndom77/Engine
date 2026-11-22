#pragma once

#include <vulkan/vulkan_raii.hpp>

#include "VulkanDevice.h"
#include "VulkanSurface.h"

namespace Engine {

class VulkanSwapchain {
public:
    VulkanSwapchain(const VulkanDevice& device, const VulkanSurface& surface, vk::Extent2D extent);

    void Recreate(vk::Extent2D extent);

    [[nodiscard]] std::optional<uint32_t> AcquireNextImage(const vk::raii::Semaphore& imageAvailable);
    [[nodiscard]] bool Present(uint32_t imageIndex);

    [[nodiscard]] const std::vector<vk::Image>& GetImages() const { return m_SwapchainImages; }
    [[nodiscard]] const vk::Image& GetImage(const uint32_t imageIndex) const { return m_SwapchainImages[imageIndex]; }
    [[nodiscard]] const vk::SurfaceFormatKHR& GetSurfaceFormat() const { return m_SwapchainSurfaceFormat; }
    [[nodiscard]] vk::Extent2D GetExtent() const { return m_SwapchainExtent; }
    [[nodiscard]] const std::vector<vk::raii::ImageView>& GetImageViews() const { return m_SwapchainImageViews; }
    [[nodiscard]] const vk::raii::ImageView& GetImageView(const uint32_t imageIndex) const { return m_SwapchainImageViews[imageIndex]; }
    [[nodiscard]] const vk::raii::Semaphore& GetRenderFinishedSemaphore(const uint32_t imageIndex) const { return m_RenderFinishedSemaphores[imageIndex]; }
private:
    void Create(vk::Extent2D extent);
    void CleanupSwapChain();

    vk::raii::SwapchainKHR m_Swapchain = nullptr;
    std::vector<vk::Image> m_SwapchainImages;
    vk::SurfaceFormatKHR m_SwapchainSurfaceFormat;
    vk::Extent2D m_SwapchainExtent;
    std::vector<vk::raii::ImageView> m_SwapchainImageViews;
    std::vector<vk::raii::Semaphore> m_RenderFinishedSemaphores;

    const VulkanDevice& m_Device;
    const VulkanSurface& m_Surface;
};

}

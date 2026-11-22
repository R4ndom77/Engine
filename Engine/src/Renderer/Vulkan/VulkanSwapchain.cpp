#include "VulkanSwapchain.h"

#include "Engine/Log.h"

namespace Engine {

VulkanSwapchain::VulkanSwapchain(const VulkanDevice& device, const VulkanSurface& surface, vk::Extent2D extent) : m_Device(device), m_Surface(surface) {
    Create(extent);
}

void VulkanSwapchain::Recreate(vk::Extent2D extent) {
    m_Device.WaitIdle();

    CleanupSwapChain();
    Create(extent);
}

static vk::SurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<vk::SurfaceFormatKHR>& availableFormats) {
    const auto formatIt = std::ranges::find_if(
        availableFormats,
        [](const auto &format) { return format.format == vk::Format::eB8G8R8A8Srgb && format.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear; });
    return formatIt != availableFormats.end() ? *formatIt : availableFormats[0];
}

static vk::PresentModeKHR ChooseSwapPresentMode(std::vector<vk::PresentModeKHR> const &availablePresentModes) {
    assert(std::ranges::any_of(availablePresentModes, [](auto presentMode) { return presentMode == vk::PresentModeKHR::eFifo; }));
    return std::ranges::any_of(availablePresentModes,
                               [](const vk::PresentModeKHR value) { return vk::PresentModeKHR::eMailbox == value; }) ?
               vk::PresentModeKHR::eMailbox :
               vk::PresentModeKHR::eFifo;
}

static vk::Extent2D ChooseSwapExtent(vk::SurfaceCapabilitiesKHR const &capabilities, vk::Extent2D extent) {
    if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
    {
        return capabilities.currentExtent;
    }

    return {
        std::clamp<uint32_t>(extent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width),
        std::clamp<uint32_t>(extent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height)
    };
}

static uint32_t ChooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const &surfaceCapabilities) {
    auto minImageCount = std::max(3u, surfaceCapabilities.minImageCount);
    if ((0 < surfaceCapabilities.maxImageCount) && (surfaceCapabilities.maxImageCount < minImageCount))
    {
        minImageCount = surfaceCapabilities.maxImageCount;
    }
    return minImageCount;
}

void VulkanSwapchain::Create(vk::Extent2D extent) {
    vk::SurfaceCapabilitiesKHR surfaceCapabilities = m_Device.GetPhysicalDevice().getSurfaceCapabilitiesKHR( *m_Surface.GetHandle() );
    m_SwapchainExtent = ChooseSwapExtent(surfaceCapabilities, extent);
    uint32_t minImageCount = ChooseSwapMinImageCount(surfaceCapabilities);

    std::vector<vk::SurfaceFormatKHR> availableFormats = m_Device.GetPhysicalDevice().getSurfaceFormatsKHR(*m_Surface.GetHandle());
    m_SwapchainSurfaceFormat = ChooseSwapSurfaceFormat(availableFormats);

    std::vector<vk::PresentModeKHR> availablePresentModes = m_Device.GetPhysicalDevice().getSurfacePresentModesKHR(*m_Surface.GetHandle());
    vk::PresentModeKHR              presentMode           = ChooseSwapPresentMode(availablePresentModes);

    vk::SwapchainCreateInfoKHR swapChainCreateInfo{.surface          = *m_Surface.GetHandle(),
                                                   .minImageCount    = minImageCount,
                                                   .imageFormat      = m_SwapchainSurfaceFormat.format,
                                                   .imageColorSpace  = m_SwapchainSurfaceFormat.colorSpace,
                                                   .imageExtent      = m_SwapchainExtent,
                                                   .imageArrayLayers = 1,
                                                   .imageUsage       = vk::ImageUsageFlagBits::eColorAttachment,
                                                   .imageSharingMode = vk::SharingMode::eExclusive,
                                                   .preTransform     = surfaceCapabilities.currentTransform,
                                                   .compositeAlpha   = vk::CompositeAlphaFlagBitsKHR::eOpaque,
                                                   .presentMode      = presentMode,
                                                   .clipped          = true};

    m_Swapchain = vk::raii::SwapchainKHR(m_Device.GetHandle(), swapChainCreateInfo);
    m_SwapchainImages = m_Swapchain.getImages();

    vk::ImageViewCreateInfo imageViewCreateInfo{ .viewType         = vk::ImageViewType::e2D,
                                                 .format           = m_SwapchainSurfaceFormat.format,
                                                 .subresourceRange = { vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1 } };
    for (auto &image : m_SwapchainImages)
    {
        imageViewCreateInfo.image = image;
        m_SwapchainImageViews.emplace_back(m_Device.GetHandle(), imageViewCreateInfo);
    }

    for (size_t i = 0; i < m_SwapchainImages.size(); i++)
    {
        m_RenderFinishedSemaphores.emplace_back(m_Device.GetHandle(), vk::SemaphoreCreateInfo());
    }
    ENGINE_DEBUG("Window Resized: {}, {}", m_SwapchainExtent.width, m_SwapchainExtent.height);
}

std::optional<uint32_t> VulkanSwapchain::AcquireNextImage(const vk::raii::Semaphore &imageAvailable) {
    auto [result, imageIndex] = m_Swapchain.acquireNextImage(UINT64_MAX, *imageAvailable, nullptr);

    if (result == vk::Result::eErrorOutOfDateKHR)
    {
        return std::nullopt;
    }
    if (result != vk::Result::eSuccess && result != vk::Result::eSuboptimalKHR)
    {
        throw std::runtime_error("failed to acquire swap chain image!");
    }
    return imageIndex;
}

bool VulkanSwapchain::Present(uint32_t imageIndex) {
    const vk::PresentInfoKHR presentInfoKHR{.waitSemaphoreCount = 1,
                                                .pWaitSemaphores    = &*m_RenderFinishedSemaphores[imageIndex],
                                                .swapchainCount     = 1,
                                                .pSwapchains        = &*m_Swapchain,
                                                .pImageIndices      = &imageIndex};
    auto result = m_Device.GetGraphicsQueue().presentKHR(presentInfoKHR);

    return result == vk::Result::eSuccess;
}

void VulkanSwapchain::CleanupSwapChain()
{
    m_SwapchainImageViews.clear();
    m_RenderFinishedSemaphores.clear();
    m_Swapchain = nullptr;
}

}

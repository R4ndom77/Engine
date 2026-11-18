#include "VulkanDevice.h"

namespace Engine {

static constexpr std::array<const char*, 1> requiredDeviceExtension = {
    vk::KHRSwapchainExtensionName
};

VulkanDevice::VulkanDevice(const VulkanInstance& instance, const VulkanSurface& surface) {
    PickPhysicalDevice(instance);
    CreateLogicalDevice(surface);
    CreateCommandPool();
}

void VulkanDevice::PickPhysicalDevice(const VulkanInstance& instance) {
    std::vector<vk::raii::PhysicalDevice> physicalDevices = instance.GetHandle().enumeratePhysicalDevices();

    vk::raii::PhysicalDevice* best = nullptr;
    uint32_t bestScore = 0;

    for (vk::raii::PhysicalDevice& device : physicalDevices) {
        uint32_t score = EvaluateDevice(device);
        if (score > bestScore) {
            bestScore = score;
            best = &device;
        }
    }

    if (best == nullptr) {
        throw std::runtime_error("Failed to find a suitable GPU");
    }
    m_PhysicalDevice = std::move(*best);
}

uint32_t VulkanDevice::EvaluateDevice(const vk::raii::PhysicalDevice &physicalDevice)
{
    auto deviceProperties = physicalDevice.getProperties();
    uint32_t score = 0;

    bool supportsVulkan1_3 = deviceProperties.apiVersion >= vk::ApiVersion13;

    auto queueFamilies = physicalDevice.getQueueFamilyProperties();
    bool supportsGraphics = std::ranges::any_of( queueFamilies, []( auto const & qfp ) { return !!( qfp.queueFlags & vk::QueueFlagBits::eGraphics ); } );

    auto availableDeviceExtensions = physicalDevice.enumerateDeviceExtensionProperties();
    bool supportsAllRequiredExtensions =
      std::ranges::all_of( requiredDeviceExtension,
                           [&availableDeviceExtensions]( auto const & requiredDeviceExtension )
                           {
                             return std::ranges::any_of( availableDeviceExtensions,
                                                         [requiredDeviceExtension]( auto const & availableDeviceExtension )
                                                         { return strcmp( availableDeviceExtension.extensionName, requiredDeviceExtension ) == 0; } );
                           } );

    auto features = physicalDevice.template getFeatures2<vk::PhysicalDeviceFeatures2,
                                                                         vk::PhysicalDeviceVulkan11Features,
                                                                         vk::PhysicalDeviceVulkan13Features,
                                                                         vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();
    bool supportsRequiredFeatures = features.template get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters &&
                                    features.template get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering &&
                                    features.template get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState;

    if (!(supportsVulkan1_3 && supportsGraphics && supportsAllRequiredExtensions && supportsRequiredFeatures)) { return 0; }

    if (deviceProperties.deviceType == vk::PhysicalDeviceType::eDiscreteGpu) {
        score += 3;
    }
    else if (deviceProperties.deviceType == vk::PhysicalDeviceType::eIntegratedGpu) {
        score += 2;
    }
    else if (deviceProperties.deviceType == vk::PhysicalDeviceType::eVirtualGpu) {
        score += 1;
    }

    return score;
}

void VulkanDevice::CreateLogicalDevice(const VulkanSurface& surface) {
    std::vector<vk::QueueFamilyProperties> queueFamilyProperties = m_PhysicalDevice.getQueueFamilyProperties();

    for (uint32_t qfpIndex = 0; qfpIndex < queueFamilyProperties.size(); qfpIndex++) {
        if ((queueFamilyProperties[qfpIndex].queueFlags & vk::QueueFlagBits::eGraphics) &&
            m_PhysicalDevice.getSurfaceSupportKHR(qfpIndex, *surface.GetHandle())) {
            m_QueueIndex = qfpIndex;
            break;
        }
    }
    if (m_QueueIndex == ~0) {
        throw std::runtime_error("Could not find a queue for graphics and present");
    }

    vk::StructureChain<vk::PhysicalDeviceFeatures2,
                       vk::PhysicalDeviceVulkan11Features,
		               vk::PhysicalDeviceVulkan13Features,
		               vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>
    featureChain = {
		        {},
		        {.shaderDrawParameters = true},
                {.synchronization2 = true, .dynamicRendering = true},
		        {.extendedDynamicState = true}
    };

    float queuePriority = 0.5f;
    vk::DeviceQueueCreateInfo deviceQueueCreateInfo{.queueFamilyIndex = m_QueueIndex, .queueCount = 1, .pQueuePriorities = &queuePriority};
    vk::DeviceCreateInfo deviceCreateInfo{.pNext                   = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
		                                  .queueCreateInfoCount    = 1,
		                                  .pQueueCreateInfos       = &deviceQueueCreateInfo,
		                                  .enabledExtensionCount   = static_cast<uint32_t>(requiredDeviceExtension.size()),
		                                  .ppEnabledExtensionNames = requiredDeviceExtension.data()};

	m_Device = vk::raii::Device(m_PhysicalDevice, deviceCreateInfo);
	m_GraphicsQueue = vk::raii::Queue(m_Device, m_QueueIndex, 0);
}

void VulkanDevice::CreateCommandPool() {
    vk::CommandPoolCreateInfo poolInfo{.flags            = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
                                       .queueFamilyIndex = m_QueueIndex};
    m_CommandPool = vk::raii::CommandPool(m_Device, poolInfo);
}

uint32_t VulkanDevice::FindMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties) const {
    vk::PhysicalDeviceMemoryProperties memProperties = m_PhysicalDevice.getMemoryProperties();

    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
    {
        if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties)
        {
            return i;
        }
    }

    throw std::runtime_error("Failed to find suitable memory type!");
}

void VulkanDevice::ImmediateSubmit(const std::function<void(const vk::raii::CommandBuffer &)> &record) const {
    vk::CommandBufferAllocateInfo allocInfo{.commandPool = m_CommandPool, .level = vk::CommandBufferLevel::ePrimary, .commandBufferCount = 1};
    vk::raii::CommandBuffer commandCopyBuffer = std::move(m_Device.allocateCommandBuffers(allocInfo).front());
    commandCopyBuffer.begin({.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit});

    record(commandCopyBuffer);

    commandCopyBuffer.end();
    m_GraphicsQueue.submit(vk::SubmitInfo{.commandBufferCount = 1, .pCommandBuffers = &*commandCopyBuffer}, nullptr);
    m_GraphicsQueue.waitIdle();
}

void VulkanDevice::WaitIdle() const {
    m_Device.waitIdle();
}

}

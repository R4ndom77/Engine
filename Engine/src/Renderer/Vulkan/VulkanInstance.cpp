#include "VulkanInstance.h"

#include "VulkanConfig.h"
#include "VulkanSurface.h"
#include <Engine/Log.h>

static const std::vector<char const*> validationLayers = {
    "VK_LAYER_KHRONOS_validation"
};

static constexpr std::array<const char*, 1> requiredDeviceExtension = {
    vk::KHRSwapchainExtensionName
};

namespace Engine {

static VKAPI_ATTR vk::Bool32 VKAPI_CALL DebugCallback(vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
                                                      vk::DebugUtilsMessageTypeFlagsEXT type,
                                                      const vk::DebugUtilsMessengerCallbackDataEXT* pCallbackData,
                                                      void*) {
    switch (severity) {
        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eError:
            ENGINE_ERROR("[Vulkan {}] {}", to_string(type), pCallbackData->pMessage);
            break;
        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning:
            ENGINE_WARN("[Vulkan {}] {}", to_string(type), pCallbackData->pMessage);
            break;
        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eInfo:
            ENGINE_INFO("[Vulkan {}] {}", to_string(type), pCallbackData->pMessage);
            break;
        default:
            ENGINE_TRACE("[Vulkan {}] {}", to_string(type), pCallbackData->pMessage);
            break;
    }

    return vk::False;
}

VulkanInstance::VulkanInstance() {
    CreateInstance();
    SetupDebugMessenger();
}

void VulkanInstance::CreateInstance() {
    constexpr vk::ApplicationInfo appInfo{
        .pApplicationName   = "Engine",
        .applicationVersion = VK_MAKE_VERSION( 1, 0, 0 ),
        .pEngineName        = "Engine",
        .engineVersion      = VK_MAKE_VERSION( 1, 0, 0 ),
        .apiVersion         = vk::ApiVersion14};

    // Get the required layers
    std::vector<char const*> requiredLayers;
    if (VulkanConfig::enableValidationLayers) {
        requiredLayers.assign(validationLayers.begin(), validationLayers.end());
    }

    // Check if the required layers are supported by the Vulkan implementation.
    auto layerProperties = m_Context.enumerateInstanceLayerProperties();
    auto unsupportedLayerIt = std::ranges::find_if(requiredLayers,
                                                       [&layerProperties](auto const &requiredLayer) {
                                                           return std::ranges::none_of(layerProperties,
                                                                [requiredLayer](auto const &layerProperty) { return strcmp(layerProperty.layerName, requiredLayer) == 0; });
                                                       });
    if (unsupportedLayerIt != requiredLayers.end()) {
        throw std::runtime_error("Required layer not supported: " + std::string(*unsupportedLayerIt));
    }

    // Get the required extensions.
    std::span<const char * const> extensions = VulkanSurface::GetRequiredInstanceExtensions();
    if (extensions.empty()) throw std::runtime_error("GLFW: Vulkan not supported");

    std::vector requiredExtensions(extensions.begin(), extensions.end());

    for (const char* e : extensions) ENGINE_TRACE("Instance extension: {}", e);

    if (VulkanConfig::enableValidationLayers) {
        requiredExtensions.push_back(vk::EXTDebugUtilsExtensionName);
    }

    // Check if the required extensions are supported by the Vulkan implementation.
    auto extensionProperties = m_Context.enumerateInstanceExtensionProperties();
    auto unsupportedPropertyIt =
        std::ranges::find_if(requiredExtensions,
                                [&extensionProperties](auto const &requiredExtension) {
                                    return std::ranges::none_of(extensionProperties,
                                                                [requiredExtension](auto const &extensionProperty) { return strcmp(extensionProperty.extensionName, requiredExtension) == 0; });
                                });
    if (unsupportedPropertyIt != requiredExtensions.end()) {
        throw std::runtime_error("Required extension not supported: " + std::string(*unsupportedPropertyIt));
    }

    vk::InstanceCreateInfo createInfo{.pApplicationInfo        = &appInfo,
                                      .enabledLayerCount       = static_cast<uint32_t>(requiredLayers.size()),
                                      .ppEnabledLayerNames     = requiredLayers.data(),
                                      .enabledExtensionCount   = static_cast<uint32_t>(requiredExtensions.size()),
                                      .ppEnabledExtensionNames = requiredExtensions.data()};
    m_Instance = vk::raii::Instance(m_Context, createInfo);
}

void VulkanInstance::SetupDebugMessenger() {
    if (!VulkanConfig::enableValidationLayers) {
        return;
    }

    vk::DebugUtilsMessageSeverityFlagsEXT severityFlags(vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
                                                        vk::DebugUtilsMessageSeverityFlagBitsEXT::eError);
    vk::DebugUtilsMessageTypeFlagsEXT     messageTypeFlags(
        vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral | vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance | vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation);
    vk::DebugUtilsMessengerCreateInfoEXT debugUtilsMessengerCreateInfoEXT{.messageSeverity = severityFlags,
                                                                          .messageType     = messageTypeFlags,
                                                                          .pfnUserCallback = &DebugCallback};
    m_DebugMessenger = m_Instance.createDebugUtilsMessengerEXT(debugUtilsMessengerCreateInfoEXT);
}

}

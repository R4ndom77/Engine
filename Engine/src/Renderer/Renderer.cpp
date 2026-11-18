#include "Renderer.h"

#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <fstream>
#include <filesystem>

#include <vulkan/vulkan_raii.hpp>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "Vulkan/VulkanInstance.h"
#include "Vulkan/VulkanSurface.h"
#include "Vulkan/VulkanDevice.h"
#include "Math/Vector.h"

constexpr std::array<const char*, 1> requiredDeviceExtension = {
    vk::KHRSwapchainExtensionName
};


#include "Engine/Log.h"

namespace Engine {

struct Vertex
{
    Math::Vec2 pos;
    Math::Vec3 color;

    static vk::VertexInputBindingDescription getBindingDescription()
    {
        return {.binding = 0, .stride = sizeof(Vertex), .inputRate = vk::VertexInputRate::eVertex};
    }

    static std::array<vk::VertexInputAttributeDescription, 2> getAttributeDescriptions()
    {
        return {{{.location = 0, .binding = 0, .format = vk::Format::eR32G32Sfloat, .offset = offsetof(Vertex, pos)},
               {.location = 1, .binding = 0, .format = vk::Format::eR32G32B32Sfloat, .offset = offsetof(Vertex, color)}}};
    }
};

const std::vector<Vertex> vertices = {
    {{-0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}},
    {{0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},
    {{0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}},
    {{-0.5f, 0.5f}, {1.0f, 1.0f, 1.0f}}
};

const std::vector<uint16_t> indices = {
    0, 1, 2, 2, 3, 0
};

struct Renderer::Impl {
    explicit Impl(Window& window) : vulkanSurface(vulkanInstance.GetHandle(), window), vulkanDevice(vulkanInstance, vulkanSurface) {}

    VulkanInstance vulkanInstance;
    VulkanSurface vulkanSurface;
    VulkanDevice vulkanDevice;

    vk::raii::SwapchainKHR swapChain = nullptr;
    std::vector<vk::Image> swapChainImages;
    vk::SurfaceFormatKHR swapChainSurfaceFormat;
    vk::Extent2D swapChainExtent;
    std::vector<vk::raii::ImageView> swapChainImageViews;
    vk::raii::PipelineLayout pipelineLayout = nullptr;
    vk::raii::Pipeline graphicsPipeline = nullptr;
    vk::raii::Buffer vertexBuffer = nullptr;
    vk::raii::DeviceMemory vertexBufferMemory = nullptr;
    vk::raii::Buffer indexBuffer = nullptr;
    vk::raii::DeviceMemory indexBufferMemory = nullptr;

    std::vector<vk::raii::CommandBuffer> commandBuffers;
    std::vector<vk::raii::Semaphore> presentCompleteSemaphores;
    std::vector<vk::raii::Semaphore> renderFinishedSemaphores;
    std::vector<vk::raii::Fence> inFlightFences;

    uint32_t frameIndex = 0;
    bool framebufferResized = false;
};

void Renderer::SetFrameBufferResized(bool frameBufferResized) {
    m_Impl->framebufferResized = frameBufferResized;
}

Renderer::Renderer(Window& window) : m_Impl(std::make_unique<Impl>(window)), m_Window(window) {
}

Renderer::~Renderer() = default;

void Renderer::Init() {
        CreateSwapChain();
        CreateImageViews();
        CreateGraphicsPipeline();
        CreateVertexBuffer();
        CreateIndexBuffer();
        CreateCommandBuffers();
        CreateSyncObjects();
}

void Renderer::DrawFrame() {
    auto fenceResult = m_Impl->vulkanDevice.GetHandle().waitForFences(*m_Impl->inFlightFences[m_Impl->frameIndex], vk::True, UINT64_MAX);
    if (fenceResult != vk::Result::eSuccess)
    {
        throw std::runtime_error("failed to wait for fence!");
    }

    auto [result, imageIndex] = m_Impl->swapChain.acquireNextImage(UINT64_MAX, *m_Impl->presentCompleteSemaphores[m_Impl->frameIndex], nullptr);

    if (result == vk::Result::eErrorOutOfDateKHR)
    {
        RecreateSwapChain();
        return;
    }
    if (result != vk::Result::eSuccess && result != vk::Result::eSuboptimalKHR)
    {
        assert(result == vk::Result::eTimeout || result == vk::Result::eNotReady);
        throw std::runtime_error("failed to acquire swap chain image!");
    }

    m_Impl->vulkanDevice.GetHandle().resetFences(*m_Impl->inFlightFences[m_Impl->frameIndex]);


    RecordCommandBuffer(imageIndex);

    vk::PipelineStageFlags waitDestinationStageMask( vk::PipelineStageFlagBits::eColorAttachmentOutput );
    const vk::SubmitInfo   submitInfo{.waitSemaphoreCount   = 1,
                                      .pWaitSemaphores      = &*m_Impl->presentCompleteSemaphores[m_Impl->frameIndex],
                                      .pWaitDstStageMask    = &waitDestinationStageMask,
                                      .commandBufferCount   = 1,
                                      .pCommandBuffers      = &*m_Impl->commandBuffers[m_Impl->frameIndex],
                                      .signalSemaphoreCount = 1,
                                      .pSignalSemaphores    = &*m_Impl->renderFinishedSemaphores[imageIndex]};

    m_Impl->vulkanDevice.GetGraphicsQueue().submit(submitInfo, *m_Impl->inFlightFences[m_Impl->frameIndex]);

    const vk::PresentInfoKHR presentInfoKHR{.waitSemaphoreCount = 1,
                                                .pWaitSemaphores    = &*m_Impl->renderFinishedSemaphores[imageIndex],
                                                .swapchainCount     = 1,
                                                .pSwapchains        = &*m_Impl->swapChain,
                                                .pImageIndices      = &imageIndex};
    result = m_Impl->vulkanDevice.GetGraphicsQueue().presentKHR(presentInfoKHR);
    // Due to VULKAN_HPP_HANDLE_ERROR_OUT_OF_DATE_AS_SUCCESS being defined, eErrorOutOfDateKHR can be checked as a result
    // here and does not need to be caught by an exception.
    if ((result == vk::Result::eSuboptimalKHR) || (result == vk::Result::eErrorOutOfDateKHR) || m_Impl->framebufferResized)
    {
        m_Impl->framebufferResized = false;
        RecreateSwapChain();
    }
    else
    {
        // There are no other success codes than eSuccess; on any error code, presentKHR already threw an exception.
        assert(result == vk::Result::eSuccess);
    }
    m_Impl->frameIndex = (m_Impl->frameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
}

void Renderer::Shutdown() {
    m_Impl->vulkanDevice.WaitIdle();
    CleanupSwapChain();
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

static vk::Extent2D ChooseSwapExtent(vk::SurfaceCapabilitiesKHR const &capabilities, Window& window) {
    // currentExtent is only set to the special "undefined" value described above
    // when the window manager lets us choose the extent ourselves; any other value
    // means the surface already dictates a fixed extent that we must use as-is.
    if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
    {
        return capabilities.currentExtent;
    }
    int width, height;
    window.GetFramebufferSize(width, height);

    return {
        std::clamp<uint32_t>(width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width),
        std::clamp<uint32_t>(height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height)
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

[[nodiscard]] static vk::raii::ShaderModule CreateShaderModule(const std::vector<char> &code, vk::raii::Device &device)
{
    vk::ShaderModuleCreateInfo createInfo{.codeSize = code.size() * sizeof(char), .pCode = reinterpret_cast<const uint32_t *>(code.data())};
    vk::raii::ShaderModule     shaderModule{device, createInfo};

    return shaderModule;
}

static std::filesystem::path GetExecutableDir() {
    return std::filesystem::canonical("/proc/self/exe").parent_path();
}

static std::vector<char> ReadFile(const std::filesystem::path& filename) {
    std::ifstream file(filename, std::ios::ate | std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename.string());
    }
    std::vector<char> buffer(file.tellg());
    file.seekg(0, std::ios::beg);
    file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
    file.close();
    return buffer;
}

static void TransitionImageLayout(
        uint32_t                imageIndex,
        vk::ImageLayout         old_layout,
        vk::ImageLayout         new_layout,
        vk::AccessFlags2        src_access_mask,
        vk::AccessFlags2        dst_access_mask,
        vk::PipelineStageFlags2 src_stage_mask,
        vk::PipelineStageFlags2 dst_stage_mask,
        std::vector<vk::Image> &swapChainImages,
        vk::raii::CommandBuffer  &commandBuffer) {
    vk::ImageMemoryBarrier2 barrier = {
        .srcStageMask        = src_stage_mask,
        .srcAccessMask       = src_access_mask,
        .dstStageMask        = dst_stage_mask,
        .dstAccessMask       = dst_access_mask,
        .oldLayout           = old_layout,
        .newLayout           = new_layout,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image               = swapChainImages[imageIndex],
        .subresourceRange    = {
            .aspectMask     = vk::ImageAspectFlagBits::eColor,
            .baseMipLevel   = 0,
            .levelCount     = 1,
            .baseArrayLayer = 0,
            .layerCount     = 1}};
    vk::DependencyInfo dependency_info = {
        .dependencyFlags         = {},
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers    = &barrier};
    commandBuffer.pipelineBarrier2(dependency_info);
}

static std::pair<vk::raii::Buffer, vk::raii::DeviceMemory> CreateBuffer(vk::DeviceSize size, vk::BufferUsageFlags usage, vk::MemoryPropertyFlags properties, VulkanDevice &device)
{
    vk::BufferCreateInfo   bufferInfo{.size = size, .usage = usage, .sharingMode = vk::SharingMode::eExclusive};
    vk::raii::Buffer       buffer          = vk::raii::Buffer(device.GetHandle(), bufferInfo);
    vk::MemoryRequirements memRequirements = buffer.getMemoryRequirements();
    vk::MemoryAllocateInfo allocInfo{.allocationSize = memRequirements.size, .memoryTypeIndex = device.FindMemoryType(memRequirements.memoryTypeBits, properties)};
    vk::raii::DeviceMemory bufferMemory = vk::raii::DeviceMemory(device.GetHandle(), allocInfo);
    buffer.bindMemory(*bufferMemory, 0);
    return {std::move(buffer), std::move(bufferMemory)};
}

static void CopyBuffer(vk::raii::Buffer &srcBuffer, vk::raii::Buffer &dstBuffer, vk::DeviceSize size, VulkanDevice &device)
{
    device.ImmediateSubmit([&](const vk::raii::CommandBuffer& cmd) {
        cmd.copyBuffer(*srcBuffer, *dstBuffer, vk::BufferCopy(0, 0, size));
    });
}

void Renderer::CreateSwapChain() {
    vk::SurfaceCapabilitiesKHR surfaceCapabilities = m_Impl->vulkanDevice.GetPhysicalDevice().getSurfaceCapabilitiesKHR( *m_Impl->vulkanSurface.GetHandle() );
    m_Impl->swapChainExtent = ChooseSwapExtent(surfaceCapabilities, m_Window);
    uint32_t minImageCount = ChooseSwapMinImageCount(surfaceCapabilities);

    std::vector<vk::SurfaceFormatKHR> availableFormats = m_Impl->vulkanDevice.GetPhysicalDevice().getSurfaceFormatsKHR(*m_Impl->vulkanSurface.GetHandle());
    m_Impl->swapChainSurfaceFormat = ChooseSwapSurfaceFormat(availableFormats);

    std::vector<vk::PresentModeKHR> availablePresentModes = m_Impl->vulkanDevice.GetPhysicalDevice().getSurfacePresentModesKHR(*m_Impl->vulkanSurface.GetHandle());
    vk::PresentModeKHR              presentMode           = ChooseSwapPresentMode(availablePresentModes);

    vk::SwapchainCreateInfoKHR swapChainCreateInfo{.surface          = *m_Impl->vulkanSurface.GetHandle(),
                                                   .minImageCount    = minImageCount,
                                                   .imageFormat      = m_Impl->swapChainSurfaceFormat.format,
                                                   .imageColorSpace  = m_Impl->swapChainSurfaceFormat.colorSpace,
                                                   .imageExtent      = m_Impl->swapChainExtent,
                                                   .imageArrayLayers = 1,
                                                   .imageUsage       = vk::ImageUsageFlagBits::eColorAttachment,
                                                   .imageSharingMode = vk::SharingMode::eExclusive,
                                                   .preTransform     = surfaceCapabilities.currentTransform,
                                                   .compositeAlpha   = vk::CompositeAlphaFlagBitsKHR::eOpaque,
                                                   .presentMode      = presentMode,
                                                   .clipped          = true};

    m_Impl->swapChain = vk::raii::SwapchainKHR(m_Impl->vulkanDevice.GetHandle(), swapChainCreateInfo);
    m_Impl->swapChainImages = m_Impl->swapChain.getImages();
}

void Renderer::CreateImageViews() {
    assert(m_Impl->swapChainImageViews.empty());

    vk::ImageViewCreateInfo imageViewCreateInfo{ .viewType         = vk::ImageViewType::e2D,
                                                 .format           = m_Impl->swapChainSurfaceFormat.format,
                                                 .subresourceRange = { vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1 } };
    for (auto &image : m_Impl->swapChainImages)
    {
        imageViewCreateInfo.image = image;
        m_Impl->swapChainImageViews.emplace_back(m_Impl->vulkanDevice.GetHandle(), imageViewCreateInfo);
    }
}

void Renderer::CreateGraphicsPipeline() {
    vk::raii::ShaderModule shaderModule = CreateShaderModule(ReadFile(GetExecutableDir() / "shaders" / "Triangle.spv"), m_Impl->vulkanDevice.GetHandle());

    vk::PipelineShaderStageCreateInfo vertShaderStageInfo{.stage = vk::ShaderStageFlagBits::eVertex, .module = shaderModule, .pName = "vertMain"};
    vk::PipelineShaderStageCreateInfo fragShaderStageInfo{.stage = vk::ShaderStageFlagBits::eFragment, .module = shaderModule, .pName = "fragMain"};
    vk::PipelineShaderStageCreateInfo shaderStages[] = {vertShaderStageInfo, fragShaderStageInfo};

    auto bindingDescription    = Vertex::getBindingDescription();
    auto attributeDescriptions = Vertex::getAttributeDescriptions();
    vk::PipelineVertexInputStateCreateInfo   vertexInputInfo{.vertexBindingDescriptionCount   = 1,
                                                             .pVertexBindingDescriptions      = &bindingDescription,
                                                             .vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size()),
                                                             .pVertexAttributeDescriptions    = attributeDescriptions.data()};

    vk::PipelineInputAssemblyStateCreateInfo inputAssembly{.topology = vk::PrimitiveTopology::eTriangleList};
    vk::PipelineViewportStateCreateInfo      viewportState{.viewportCount = 1, .scissorCount = 1};

    vk::PipelineRasterizationStateCreateInfo rasterizer{.depthClampEnable        = vk::False,
                                                        .rasterizerDiscardEnable = vk::False,
                                                        .polygonMode             = vk::PolygonMode::eFill,
                                                        .cullMode                = vk::CullModeFlagBits::eBack,
                                                        .frontFace               = vk::FrontFace::eClockwise,
                                                        .depthBiasEnable         = vk::False,
                                                        .lineWidth               = 1.0f};

    vk::PipelineMultisampleStateCreateInfo multisampling{.rasterizationSamples = vk::SampleCountFlagBits::e1, .sampleShadingEnable = vk::False};

    vk::PipelineColorBlendAttachmentState colorBlendAttachment{
        .blendEnable    = vk::False,
        .colorWriteMask = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG | vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA};

    vk::PipelineColorBlendStateCreateInfo colorBlending{
        .logicOpEnable = vk::False, .logicOp = vk::LogicOp::eCopy, .attachmentCount = 1, .pAttachments = &colorBlendAttachment};

    std::vector<vk::DynamicState>      dynamicStates = {vk::DynamicState::eViewport, vk::DynamicState::eScissor};
    vk::PipelineDynamicStateCreateInfo dynamicState{.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()), .pDynamicStates = dynamicStates.data()};

    vk::PipelineLayoutCreateInfo pipelineLayoutInfo{.setLayoutCount = 0, .pushConstantRangeCount = 0};
    m_Impl->pipelineLayout = vk::raii::PipelineLayout(m_Impl->vulkanDevice.GetHandle(), pipelineLayoutInfo);

    vk::StructureChain<vk::GraphicsPipelineCreateInfo, vk::PipelineRenderingCreateInfo> pipelineCreateInfoChain = {
        {.stageCount          = 2,
         .pStages             = shaderStages,
         .pVertexInputState   = &vertexInputInfo,
         .pInputAssemblyState = &inputAssembly,
         .pViewportState      = &viewportState,
         .pRasterizationState = &rasterizer,
         .pMultisampleState   = &multisampling,
         .pColorBlendState    = &colorBlending,
         .pDynamicState       = &dynamicState,
         .layout              = m_Impl->pipelineLayout,
         .renderPass          = nullptr},
        {.colorAttachmentCount = 1, .pColorAttachmentFormats = &m_Impl->swapChainSurfaceFormat.format}};

    m_Impl->graphicsPipeline = vk::raii::Pipeline(m_Impl->vulkanDevice.GetHandle(), nullptr, pipelineCreateInfoChain.get<vk::GraphicsPipelineCreateInfo>());
}

void Renderer::CreateCommandBuffers() {
    vk::CommandBufferAllocateInfo allocInfo{.commandPool = m_Impl->vulkanDevice.GetCommandPool(), .level = vk::CommandBufferLevel::ePrimary, .commandBufferCount = MAX_FRAMES_IN_FLIGHT};
    m_Impl->commandBuffers = vk::raii::CommandBuffers( m_Impl->vulkanDevice.GetHandle(), allocInfo );
}

void Renderer::RecordCommandBuffer(uint32_t imageIndex) {
    auto &commandBuffer = m_Impl->commandBuffers[m_Impl->frameIndex];
    commandBuffer.begin({});

    // Transition the image layout for rendering
    TransitionImageLayout(
        imageIndex,
        vk::ImageLayout::eUndefined,
        vk::ImageLayout::eColorAttachmentOptimal,
        {},
        vk::AccessFlagBits2::eColorAttachmentWrite,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        m_Impl->swapChainImages,
        commandBuffer
    );

    // Set up the color attachment
    vk::ClearValue clearColor = vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f);
    vk::RenderingAttachmentInfo attachmentInfo = {
        .imageView   = m_Impl->swapChainImageViews[imageIndex],
        .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
        .loadOp      = vk::AttachmentLoadOp::eClear,
        .storeOp     = vk::AttachmentStoreOp::eStore,
        .clearValue  = clearColor};

    // Set up the rendering info
    vk::RenderingInfo renderingInfo = {
        .renderArea           = {.offset = {0, 0}, .extent = m_Impl->swapChainExtent},
        .layerCount           = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments    = &attachmentInfo};

    // Begin rendering
    commandBuffer.beginRendering(renderingInfo);

    // Rendering commands will go here
    commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *m_Impl->graphicsPipeline);
    commandBuffer.setViewport(0, vk::Viewport(0.0f, 0.0f, static_cast<float>(m_Impl->swapChainExtent.width), static_cast<float>(m_Impl->swapChainExtent.height), 0.0f, 1.0f));
    commandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(0, 0), m_Impl->swapChainExtent));

    //Vertex
    commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *m_Impl->graphicsPipeline);

    commandBuffer.bindVertexBuffers(0, *m_Impl->vertexBuffer, {0});
    commandBuffer.bindIndexBuffer(*m_Impl->indexBuffer, 0, vk::IndexType::eUint16);

    commandBuffer.draw(static_cast<uint32_t>(vertices.size()), 1, 0, 0);

    //Rendering:
    commandBuffer.drawIndexed(static_cast<uint32_t>(indices.size()), 1, 0, 0, 0);

    // End rendering
    commandBuffer.endRendering();

    // Transition the image layout for presentation
    TransitionImageLayout(
        imageIndex,
        vk::ImageLayout::eColorAttachmentOptimal,
        vk::ImageLayout::ePresentSrcKHR,
        vk::AccessFlagBits2::eColorAttachmentWrite,
        {},
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::PipelineStageFlagBits2::eBottomOfPipe,
        m_Impl->swapChainImages,
        commandBuffer
    );

    commandBuffer.end();
}

void Renderer::CreateSyncObjects() {
    assert(m_Impl->presentCompleteSemaphores.empty() && m_Impl->renderFinishedSemaphores.empty() && m_Impl->inFlightFences.empty());

    for (size_t i = 0; i < m_Impl->swapChainImages.size(); i++)
    {
        m_Impl->renderFinishedSemaphores.emplace_back(m_Impl->vulkanDevice.GetHandle(), vk::SemaphoreCreateInfo());
    }

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        m_Impl->presentCompleteSemaphores.emplace_back(m_Impl->vulkanDevice.GetHandle(), vk::SemaphoreCreateInfo());
        m_Impl->inFlightFences.emplace_back(m_Impl->vulkanDevice.GetHandle(), vk::FenceCreateInfo{.flags = vk::FenceCreateFlagBits::eSignaled});
    }
}

void Renderer::CleanupSwapChain()
{
    m_Impl->swapChainImageViews.clear();
    m_Impl->swapChain = nullptr;
}

void Renderer::RecreateSwapChain()
{
    int width = 0, height = 0;
    m_Window.GetFramebufferSize(width, height);
    while ((width == 0 || height == 0) && !m_Window.ShouldClose()) {
        m_Window.GetFramebufferSize(width, height);
        glfwWaitEvents();
    }
    if (m_Window.ShouldClose()) {
        return;
    }

    m_Impl->vulkanDevice.WaitIdle();

    CleanupSwapChain();

    CreateSwapChain();
    CreateImageViews();
}

void Renderer::CreateVertexBuffer()
{
    vk::DeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();

    auto [stagingBuffer, stagingBufferMemory] =
        CreateBuffer(bufferSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent, m_Impl->vulkanDevice);

    void *dataStaging = stagingBufferMemory.mapMemory(0, bufferSize);
    memcpy(dataStaging, vertices.data(), bufferSize);
    stagingBufferMemory.unmapMemory();

    std::tie(m_Impl->vertexBuffer, m_Impl->vertexBufferMemory) =
      CreateBuffer(bufferSize, vk::BufferUsageFlagBits::eVertexBuffer | vk::BufferUsageFlagBits::eTransferDst, vk::MemoryPropertyFlagBits::eDeviceLocal, m_Impl->vulkanDevice);

    CopyBuffer(stagingBuffer, m_Impl->vertexBuffer, bufferSize, m_Impl->vulkanDevice);
}

void Renderer::CreateIndexBuffer()
{
    vk::DeviceSize bufferSize = sizeof(indices[0]) * indices.size();

    auto [stagingBuffer, stagingBufferMemory] =
        CreateBuffer(bufferSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent, m_Impl->vulkanDevice);

    void *data = stagingBufferMemory.mapMemory(0, bufferSize);
    memcpy(data, indices.data(), (size_t) bufferSize);
    stagingBufferMemory.unmapMemory();

    std::tie(m_Impl->indexBuffer, m_Impl->indexBufferMemory) =
        CreateBuffer(bufferSize, vk::BufferUsageFlagBits::eIndexBuffer | vk::BufferUsageFlagBits::eTransferDst, vk::MemoryPropertyFlagBits::eDeviceLocal, m_Impl->vulkanDevice);

    CopyBuffer(stagingBuffer, m_Impl->indexBuffer, bufferSize, m_Impl->vulkanDevice);
}

}

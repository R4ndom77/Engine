#pragma once
#include <filesystem>

#include "VulkanDevice.h"

namespace Engine {

struct VulkanPipelineDesc {
    std::filesystem::path shaderPath;
    vk::Format colorFormat;
};

class VulkanPipeline {
public:
    VulkanPipeline(const VulkanDevice& device, const VulkanPipelineDesc& desc);

    [[nodiscard]] const vk::raii::Pipeline& GetHandle() const {return m_Pipeline; }
    [[nodiscard]] const vk::raii::PipelineLayout& GetLayout() const { return m_Layout; }
private:
    vk::raii::PipelineLayout m_Layout = nullptr;
    vk::raii::Pipeline m_Pipeline = nullptr;
};

}

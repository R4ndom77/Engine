#pragma once

#include <cstdint>

#include "VulkanBuffer.h"

namespace Engine {

struct VulkanMesh {
    VulkanBuffer vertexBuffer;
    VulkanBuffer indexBuffer;
    uint32_t indexCount;
};

}

#pragma once

#include <cstdint>
#include <span>

namespace Engine {

class VulkanSurface {
public:
    static const std::span<const char* const> GetRequiredInstanceExtensions();
};

}

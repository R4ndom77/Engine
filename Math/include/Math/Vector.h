#pragma once

#include <type_traits>

namespace Math {

    struct Vec2 {
        float x = 0.0f;
        float y = 0.0f;
    };

    struct Vec3 {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
    };

    struct Vec4 {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float w = 0.0f;
    };

    //Check Vulkan compatibility
    static_assert(sizeof(Vec2) == 8);
    static_assert(std::is_standard_layout_v<Vec2>);
    static_assert(std::is_trivially_copyable_v<Vec2>);

    static_assert(sizeof(Vec3) == 12);
    static_assert(std::is_standard_layout_v<Vec3>);
    static_assert(std::is_trivially_copyable_v<Vec3>);

    static_assert(sizeof(Vec4) == 16);
    static_assert(std::is_standard_layout_v<Vec4>);
    static_assert(std::is_trivially_copyable_v<Vec4>);

}

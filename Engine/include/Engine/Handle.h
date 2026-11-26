#pragma once
#include <cstdint>

namespace Engine {

template<typename Tag>
struct Handle {
    bool operator==(const Handle&) const = default;

    uint32_t index = UINT32_MAX;
    uint32_t generation = 0;
    [[nodiscard]] bool IsSet() const { return index != UINT32_MAX; }
};

}

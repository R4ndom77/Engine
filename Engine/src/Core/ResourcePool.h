#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "Engine/Handle.h"

namespace Engine {

template<typename T, typename Tag>
class ResourcePool {
public:
    using HandleType = Handle<Tag>;

    [[nodiscard]] HandleType Create(T&& object) {
        if (m_FreeList.empty()) {
            m_Slots.emplace_back(Slot{.object = std::move(object), .generation = 0});

            const auto index = static_cast<uint32_t>(m_Slots.size() - 1);
            return { index, 0 };
        }

        uint32_t index = m_FreeList.back();
        m_Slots[index].object = std::move(object);
        m_FreeList.pop_back();

        return { index, m_Slots[index].generation };
    }

    [[nodiscard]] T* Get(HandleType handle) {
        if (IsValid(handle)) {
            return &*m_Slots[handle.index].object;
        }
        return nullptr;
    }
    [[nodiscard]] const T* Get(HandleType handle) const {
        if (IsValid(handle)) {
            return &*m_Slots[handle.index].object;
        }
        return nullptr;
    }

    [[nodiscard]] std::optional<T> Take(HandleType handle) {
        if (IsValid(handle)) {
            Slot& slot = m_Slots[handle.index];

            std::optional<T> object = std::move(slot.object);
            slot.object.reset();
            ++slot.generation;
            m_FreeList.push_back(handle.index);
            return object;
        }
        return std::nullopt;
    }

    [[nodiscard]] bool IsValid(HandleType handle) const {
        return handle.index < m_Slots.size()
            && m_Slots[handle.index].object.has_value()
            && m_Slots[handle.index].generation == handle.generation;
    }

private:
    struct Slot {
        std::optional<T> object;
        uint32_t generation = 0;
    };

    std::vector<Slot>     m_Slots;
    std::vector<uint32_t> m_FreeList;
};

}

#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>

namespace ECS {
using Entity = uint64_t;
inline constexpr int32_t MAX_ENTITIES = 1000;
using ComponentID = std::size_t;

inline std::atomic<ComponentID>& ComponentIDCounter() {
    static std::atomic<ComponentID> counter {0};
    return counter;
}

template<typename T>
ComponentID getComponentID() {
    static const ComponentID id = ComponentIDCounter().fetch_add(1, std::memory_order_relaxed);
    return id;
}

} // namespace ECS
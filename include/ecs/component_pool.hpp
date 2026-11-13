#pragma once

#include "core.hpp"
#include "sparse_set.hpp"
#include <concepts>
#include <expected>
#include <functional>

namespace ECS {
class IComponentPool {
    public:
    virtual ~IComponentPool() = default;
    virtual void remove(Entity) = 0;
};

template<typename T>
class ComponentPool : public IComponentPool {
    public:
    template<typename U> requires std::constructible_from<T, U&&>
    T& set(Entity e, U&& comp) { return m_storage.set(e, std::forward<U>(comp)); }
    std::expected<std::reference_wrapper<T>, ECSError> get(Entity e) { return m_storage.get(e); }
    void remove(Entity e) override { m_storage.remove(e); };
    bool contains(Entity e) { return m_storage.contains(e); }

    private:
    SparseSet<T> m_storage {};
};

} // namespace ECS
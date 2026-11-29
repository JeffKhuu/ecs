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
    virtual size_t size() const = 0;
    virtual const std::vector<Entity>& get_entities() const = 0;
};

template<typename T>
class ComponentPool : public IComponentPool {
    public:
    template<typename U> requires std::constructible_from<T, U&&>
    T& set(Entity e, U&& comp) { return m_storage.set(e, std::forward<U>(comp)); }
    std::expected<std::reference_wrapper<T>, ECSError> get(Entity e) { return m_storage.get(e); }
    bool contains(Entity e) const { return m_storage.contains(e); }

    void remove(Entity e) override { m_storage.remove(e); };
    const std::vector<Entity>& get_entities() const override { return m_storage.get_entities(); }
    size_t size() const override  { return m_storage.size(); }

    private:
    SparseSet<T> m_storage {};
};

} // namespace ECS
#pragma once 

#include "component_pool.hpp"
#include "core.hpp"
#include "component_pool_registry.hpp"
#include "errors.hpp"
#include <concepts>
#include <expected>
#include <functional>

namespace ECS {
class World {
    public:
    Entity make_entity() { return m_next_entity++; };

    void remove_entity(Entity e) {
        m_registry.remove_entity(e);
    };

    template<typename T>
    std::expected<std::reference_wrapper<T>, ECSError> get_component(Entity);
    template<typename T, typename U> requires std::constructible_from<T, U&&>
    T& add_component(Entity, U&&);

    template<typename T>
    std::expected<void, ECSError> remove_component(Entity);

    template<typename T>
    std::expected<std::reference_wrapper<ComponentPool<T>>, ECSError> get_component_pool();

    private:
    ComponentPoolRegistry m_registry {}; 
    Entity m_next_entity{0};
};

template<typename T>
std::expected<std::reference_wrapper<T>, ECSError> World::get_component(Entity e) {
    return m_registry.get_component_pool<T>().and_then([e](ComponentPool<T> pool){
        return pool.get(e);
    });
}

template<typename T, typename U> requires std::constructible_from<T, U&&>
T& World::add_component(Entity e, U&& component) {
    ComponentPool<T>& pool = !m_registry.contains<T>() 
        ? m_registry.add_component_pool<T>() 
        : m_registry.get_component_pool<T>()->get();
    return pool.set(e, std::forward<U>(component));
}

template<typename T>
std::expected<void, ECSError> World::remove_component(Entity e) {
    auto res = m_registry.get_component_pool<T>();
    if(!res) {
        return std::unexpected(ECSError::ComponentNotInRegistry);
    }
    ComponentPool<T> pool = *res;
    pool.remove(e);

    return {};
}

template<typename T>
std::expected<std::reference_wrapper<ComponentPool<T>>, ECSError> World::get_component_pool() {
    return m_registry.get_component_pool<T>();
}

} // namespace ECS
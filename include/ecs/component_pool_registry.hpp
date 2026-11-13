#pragma once

#include "component_pool.hpp"
#include "core.hpp"
#include <algorithm>
#include <expected>
#include <functional>
#include <memory>
#include <vector>

namespace ECS {

class ComponentPoolRegistry {
    public:
        template<typename T>
        ComponentPool<T>& add_component_pool();

        template<typename T>
        std::expected<std::reference_wrapper<ComponentPool<T>>, ECSError> get_component_pool();


        template<typename T>
        bool contains();

        void remove_entity(Entity e) {
            for(const std::unique_ptr<IComponentPool>& pool : m_pools) {
                pool->remove(e);
            }
        }

    private:
        std::vector<std::unique_ptr<IComponentPool>> m_pools;

        void ensure_registry_size(const ComponentID& id) {
            if(id < m_pools.capacity()) return;

            size_t new_size = std::max(id, m_pools.capacity()*2);
            m_pools.resize(new_size);
        }
};

template<typename T>
bool ComponentPoolRegistry::contains() {
    ComponentID id = getComponentID<T>();

    return id < m_pools.size() && m_pools[id] != nullptr;
}

template<typename T>
ComponentPool<T>& ComponentPoolRegistry::add_component_pool() {
    ComponentID id = getComponentID<T>();
    ensure_registry_size(id);

    // Since we will be inserting into the vector, we need to handle making sure .size() is correct
    if(id >= m_pools.size()) m_pools.resize(id+1);

    if(!m_pools[id]) {
        m_pools[id] = std::make_unique<ComponentPool<T>>();
    }         

    return std::ref(static_cast<ComponentPool<T>&>(*m_pools[id]));
}

template<typename T>
std::expected<std::reference_wrapper<ComponentPool<T>>, ECSError> ComponentPoolRegistry::get_component_pool() {
    ComponentID id = getComponentID<T>();
    if (!contains<T>()) {
        return std::unexpected(ECSError::ComponentNotInRegistry);
    }

    return std::ref(static_cast<ComponentPool<T>&>(*m_pools[id]));
}

} // namespace ECS
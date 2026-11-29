#pragma once

#include "component_pool.hpp"
#include "core.hpp"
#include "world.hpp"
#include <iterator>
#include <tuple>
#include <vector>

namespace ECS {

    /// Query finds and returns all entities in a given world that have all of the specified components.
    /// For a query Q, Q has all of the following invariants:
    ///     - Q CAN modify the internal data of non-const components
    ///     - Q CANNOT add/remove components from an entity
    ///     - Q CANNOT add/remove entities from the world
    ///     - Q is valid for only a single iteration
    template<typename Component, typename... Components>
    class Query {
        public:
        Query(World& world) : m_world(world) {
        };

        struct Iterator {
            using iterator_category = std::forward_iterator_tag;
            using value_type = std::tuple<Entity, Component&, Components&...>;

            value_type operator*() const; 
            Iterator& operator++();
            bool operator!=(const Iterator& other) const;

            Iterator(size_t index, IComponentPool* pool, const Query& query) : m_current_index(index), m_pool{pool}, m_query{query} {};

            private:
            /// pointer to the current entity that has all the specified components OR nullptr when no entity meets the requirements
            size_t m_current_index;
            IComponentPool* m_pool;

            const Query& m_query;
        };
        Iterator begin();
        Iterator end();

        private:
        World& m_world;
        bool matches(Entity) const;
        IComponentPool* get_smallest_pool() const;
    };


    /// `matches` takes an Entity and returns true iff the entity has all the component types
    /// otherwise returns false
    template<typename Component, typename... Components>
    bool Query<Component, Components...>::matches(Entity e) const {

        auto result = m_world.get_component_pool<std::remove_cv_t<Component>>();
        if(!result) return false;
        ComponentPool<std::remove_cv_t<Component>>& pool = *result;


        return pool.contains(e) && ([&]() -> bool { 
            auto result = m_world.get_component_pool<std::remove_cv_t<Components>>();
            if(!result) return false;
            ComponentPool<std::remove_cv_t<Components>>& component_pool = *result;
            return component_pool.contains(e);
        }() && ...);
    }

    /// `get_least_entities` searches each component pool from the given components and returns the component list with
    /// the least number of entities or none if a given component does not have any entities associated with it.
    template<typename Component, typename... Components>
    IComponentPool* Query<Component, Components...>::get_smallest_pool() const {
        auto result = m_world.get_component_pool<std::remove_cv_t<Component>>();
        // If the first component does not have a component pool, we know that NO entities have this component
        if(!result.has_value()) return nullptr;
        ComponentPool<std::remove_cv_t<Component>>& pool = *result;

        IComponentPool* current_smallest = &pool;

        template for (constexpr auto tag : {std::type_identity<Components>{}...}) {
            using CurrentComponent = typename decltype(tag)::type;
            auto result = m_world.get_component_pool<std::remove_cv_t<CurrentComponent>>();
            if(!result.has_value()) return nullptr;

            ComponentPool<std::remove_cv_t<CurrentComponent>>& pool = *result;
            IComponentPool* entities = &pool;
            current_smallest = entities->size() < current_smallest->size() ? entities : current_smallest;
        }
        return current_smallest;
    }

    template<typename Component, typename... Components>
    bool Query<Component, Components...>::Iterator::operator!=(const Iterator& other) const {
        return this->m_pool != nullptr && this->m_current_index != other.m_current_index;
    }

    template<typename Component, typename... Components>
    Query<Component, Components...>::Iterator& Query<Component, Components...>::Iterator::operator++() {
        // Iterate to the next valid entity or one passed the end of the smallest entity pool
        while(++m_current_index < m_pool->size()) {
            if(m_query.matches(m_pool->get_entities()[m_current_index])) {
                return *this;
            }
        }
        return *this;
    }

    template<typename Component, typename... Components>
    Query<Component, Components...>::Iterator::value_type Query<Component, Components...>::Iterator::operator*() const {
        Entity e = this->m_pool->get_entities()[this->m_current_index];
        World& world = this->m_query.m_world;

        return std::make_tuple(e, *world.get_component<std::remove_cv_t<Component>>(e), *world.get_component<std::remove_cv_t<Components>>(e)...);
    }

    template<typename Component, typename... Components>
    Query<Component, Components...>::Iterator Query<Component, Components...>::begin() {
        auto pool= get_smallest_pool();
        if(!pool) return Iterator{ 0, nullptr, *this };

        for(size_t i = 0; i < pool->size(); ++i) {
            if(matches(pool->get_entities()[i])) {
                return Iterator {0, pool, *this};
            }
        }
        return Iterator { 0, nullptr, *this };
    }

    template<typename Component, typename... Components>
    Query<Component, Components...>::Iterator Query<Component, Components...>::end() {
        auto result = get_smallest_pool();
        if(!result) return Iterator{ 0, nullptr, *this };
        return Iterator { result->size(), result, *this };
    }
}
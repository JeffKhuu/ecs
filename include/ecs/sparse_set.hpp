#pragma once 

#include <algorithm>
#include <concepts>
#include <functional>
#include <limits>
#include <utility>
#include <vector>
#include <expected>
#include "core.hpp"
#include "errors.hpp"

namespace ECS {

template<typename T>
struct SparseSet {
    private:
    std::vector<size_t> m_sparse {};
    std::vector<Entity> m_dense {};
    std::vector<T> m_dense_components {};

    static constexpr size_t INVALID{std::numeric_limits<size_t>::max()};

    void ensure_sparse_size(Entity);

    public:
    SparseSet () : m_sparse(16, INVALID), m_dense{}, m_dense_components{} {};

    // We choose to take Entity by value because our Entity (as defined in ecs/core.hpp) is relatively small
    // We use perfect forwarding for our components to be able to copy lvalues and move rvalues into the dense vec

    template<typename U> requires std::constructible_from<T, U&&>
    T& set(Entity, U&&);
    std::expected<std::reference_wrapper<T>, ECSError> get(Entity);
    void remove(Entity);
    bool contains(Entity e) const { return e < m_sparse.capacity() && m_sparse[e] != INVALID; }
    size_t size() const { return m_dense.size(); }
    const std::vector<Entity> &get_entities() const { return m_dense; }
};

template<typename T>
std::expected<std::reference_wrapper<T>, ECSError> SparseSet<T>::get(Entity e) {
    if (e >= m_sparse.size() || !contains(e)) return std::unexpected(ECSError::EntityDoesNotHaveComponent);

    return std::ref(m_dense_components[m_sparse[e]]);
}

template<typename T>
void SparseSet<T>::ensure_sparse_size(Entity e) {
    if (e < m_sparse.capacity()) return;

    size_t new_size = std::max(e, m_sparse.capacity() * 2);
    m_sparse.resize(new_size, INVALID);
}

/// `set` sets the given Entity's component to the given component and returns a reference to the component.
/// This method invalidates all existing references to components inside the sparse set.
template<typename T> 
template<typename U> requires std::constructible_from<T, U&&>
T& SparseSet<T>::set(Entity e, U&& component) {
    ensure_sparse_size(e);

    if(m_sparse[e] == INVALID) {
        m_sparse[e] = m_dense.size();

        // We need to maintain the environment that m_dense.size() == m_dense_components.size()
        m_dense.push_back(e);
        m_dense_components.push_back(std::forward<U>(component));
    } else {
        m_dense_components[m_sparse[e]] = component;
    }
    return m_dense_components[m_sparse[e]];
}

/// `remove` removes the given Entity from the sparse set.
/// This method invalidates all existing references to all components inside the sparse set.
template<typename T>
void SparseSet<T>::remove(Entity e) {
    T& to_remove = m_dense_components[m_sparse[e]];

    size_t last_index = m_dense.size() - 1;
    Entity last_entity = m_dense[last_index];
    std::swap(to_remove, m_dense_components[m_sparse[last_entity]]);

    m_dense[m_sparse[e]] = last_entity;
    m_sparse[last_entity] = m_sparse[e];
    m_sparse[e] = INVALID;

    m_dense.pop_back();
    m_dense_components.pop_back();
}

} // namespace ECS
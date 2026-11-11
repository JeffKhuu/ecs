#pragma once 

#include <algorithm>
#include <functional>
#include <limits>
#include <utility>
#include <vector>
#include <expected>
#include "core.hpp"

namespace ECS {
enum struct SparseSetError {
    ENTITY_OUT_OF_BOUNDS,
    ENTITY_DOES_NOT_HAVE_COMPONENT,
};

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

    T& set(const Entity, const T&&);
    std::expected<void, SparseSetError> remove(Entity);
    std::expected<std::reference_wrapper<T>, SparseSetError> get(Entity);
    bool contains(Entity);
};

template<typename T>
std::expected<std::reference_wrapper<T>, SparseSetError> SparseSet<T>::get(Entity e) {
    if (e >= m_sparse.size()) return std::unexpected(SparseSetError::ENTITY_OUT_OF_BOUNDS);
    if (!contains(e)) return std::unexpected(SparseSetError::ENTITY_DOES_NOT_HAVE_COMPONENT);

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
T& SparseSet<T>::set(const Entity e, const T&& component) {
    ensure_sparse_size(e);

    if(m_sparse[e] == INVALID) {
        m_sparse[e] = m_dense.size();

        // We need to maintain the environment that m_dense.size() == m_dense_components.size()
        m_dense.push_back(e);
        m_dense_components.push_back(std::move(component));
    } else {
        m_dense_components[m_sparse[e]] = component;
    }
    return m_dense_components[m_sparse[e]];
}

/// `remove` removes the given Entity from the sparse set.
/// This method invalidates all existing references to all components inside the sparse set.
template<typename T>
std::expected<void, SparseSetError> SparseSet<T>::remove(Entity e) {
    if(e >= m_sparse.size()) return std::unexpected(SparseSetError::ENTITY_OUT_OF_BOUNDS); // Cannot remove entities that aren't represented 

    T& to_remove = m_dense_components[m_sparse[e]];
    ~to_remove;

    size_t last_index = m_dense.size() - 1;
    Entity last_entity = m_dense[last_index];
    m_dense_components[m_sparse[e]] = m_dense_components[m_sparse[last_entity]];
    m_dense[m_sparse[e]] = last_entity;
    m_sparse[last_entity] = m_sparse[e];
    m_sparse[e] = INVALID;

    m_dense.pop_back();
    m_dense_components.pop_back();

    return {};
}

template<typename T>
bool SparseSet<T>::contains(Entity e){
    return m_sparse[e] != INVALID;
}
} // namespace ECS
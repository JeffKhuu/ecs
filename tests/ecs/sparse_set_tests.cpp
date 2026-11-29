#include <gtest/gtest.h>
#include "../../include/ecs/sparse_set.hpp"

TEST(SparseSetTests, TestAdding) {
    ECS::SparseSet<int> set {};
    ECS::Entity e0 {0};
    ECS::Entity e1 {1};

    ASSERT_FALSE(set.contains(e0));
    ASSERT_FALSE(set.contains(e1));

    set.set(e0, 5);
    set.set(e1, 15);

    ASSERT_TRUE(set.contains(e0));
    ASSERT_TRUE(set.contains(e1));

    ASSERT_EQ(set.get(e0), 5);
    ASSERT_EQ(set.get(e1), 15);
}

TEST(SparseSetTests, TestRemoving) {
    ECS::SparseSet<int> set {};
    ECS::Entity e0 {0};
    ECS::Entity e1 {1};
    ECS::Entity e2 {2};
    set.set(e0, 5);
    set.set(e1, 15);
    set.set(e2, -3);

    ASSERT_EQ(set.get(e0), 5);
    ASSERT_EQ(set.get(e1), 15);
    ASSERT_EQ(set.get(e2), -3);

    set.remove(e1);
    ASSERT_FALSE(set.contains(e1));

    ASSERT_EQ(set.get(e0), 5);
    ASSERT_EQ(set.get(e2), -3);
}

TEST(SparseSetTests, TestNotContains) {
    ECS::SparseSet<int> set {};
    ECS::Entity e0 {0};
    ECS::Entity e1 {1};
    ECS::Entity e2 {2};
    set.set(e0, 5);
    set.set(e2, -3);

    ASSERT_FALSE(set.contains(e1));
    ASSERT_EQ(set.get(e0), 5);
    ASSERT_EQ(set.get(e2), -3);
}



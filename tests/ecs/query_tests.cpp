#include <gtest/gtest.h>
#include "../../include/ecs/world.hpp"
#include "../../include/ecs/query.hpp"

TEST(QueryTests, TestQuery) {
    using namespace ECS;
    struct Component1 {
        int32_t a, b, c;
    };
    struct Component2 {
        float a, b;
    };

    struct Component3 {
        std::string name;
    };

    World world { };
    Entity e0 = world.make_entity();
    Entity e1 = world.make_entity();
    Entity e2 = world.make_entity();

    world.add_component<Component1>(e0, Component1 { 1, 2, 3});
    world.add_component<Component1>(e1, Component1 { 10, 20, 30});
    world.add_component<Component1>(e2, Component1 { 0,0, 0});

    world.add_component<Component2>(e0, Component2 {3.14f, 0.0f});
    world.add_component<Component2>(e1, Component2 {-0.1f, -0.1f});

    world.add_component<Component3>(e0, Component3{ "test" });

    for (auto [
        entity, 
        c1
    ] : Query<Component1>(world)) {
        ASSERT_TRUE((entity == 0) || (entity == 1) || (entity == 2));
    }

    for (auto [
        entity, 
        c1, 
        c2
    ] : Query<Component1, Component2>(world)) {
        ASSERT_TRUE((entity == 0) || (entity == 1));
    }

    for (auto [
        entity, 
        c3
    ] : Query<Component3>(world)) {
        ASSERT_EQ(entity, 0);
    }

    for (auto [
        entity, 
        c1,
        c2,
        c3
    ] : Query<Component1, Component2, Component3>(world)) {
        ASSERT_EQ(entity, 0);
    }
}

TEST(QueryTests, TestEmptyQuery) {
    using namespace ECS;

    struct Component1 {
        int32_t a, b, c;
    };

    World world { };
    Entity e0 = world.make_entity();
    for(auto [entity, c] : Query<Component1>(world)) {
        ASSERT_TRUE(false);
    }
}

TEST(QueryTests, TestRepeatedQuery) {
    using namespace ECS;

    struct Component1 {
        int32_t a, b, c;
    };

    World world { };
    Entity e0 = world.make_entity();
    world.add_component<Component1>(e0, Component1 { 1, 2, 3 });

    Query<Component1> q{world};

    for(auto [entity, c] : q) {
        ASSERT_EQ(entity, e0);
        ASSERT_EQ(c.a, 1);
        ASSERT_EQ(c.b, 2);
        ASSERT_EQ(c.c,3);
    }
    for(auto [entity, c] : q) {
        ASSERT_EQ(entity, e0);
        ASSERT_EQ(c.a, 1);
        ASSERT_EQ(c.b, 2);
        ASSERT_EQ(c.c,3);
    }
}

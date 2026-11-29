#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <print>
#include "ecs/world.hpp"
#include "ecs/query.hpp"

struct Transform {
    float_t x, y, z;
};

struct RigidBody {
    float speed;
    float acceleration;
};

struct Color {
    int c;
};

int main() {
    sf::RenderWindow window { sf::VideoMode{{800, 600}}, "Physics Engine"};

    ECS::World world { };
    ECS::Entity e = world.make_entity();
    ECS::Entity e2 = world.make_entity();
    ECS::Entity e3 = world.make_entity();
    ECS::Entity e4 = world.make_entity();
    Transform test { 10, 20, 30}; 
    Transform test2 { 20, 30, 40}; 
    world.add_component<Transform>(e, test);
    world.add_component<Transform>(e3, test2);
    world.add_component<Transform>(e4, Transform { 0,0,0 });
    world.add_component<RigidBody>(e, RigidBody {5, 0});
    world.add_component<RigidBody>(e2, RigidBody {4, 0});
    world.add_component<Color>(e, Color { 1});
    world.add_component<Color>(e2, Color { 3});

    for (auto [
        entity, 
        rb, 
        transform, 
        c
    ] : ECS::Query<RigidBody, Transform, const Color>(world)) {
        std::println("Found a transform on entity {}", entity);
        std::println("It has values {} {} {}", transform.x, transform.y, transform.z);
        std::println("It has values {} {} ", rb.acceleration, rb.speed);
        std::println("It has color {} ", c.c );
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if(event->is<sf::Event::Closed>()) window.close();
        }
        
        window.display();
    }
}

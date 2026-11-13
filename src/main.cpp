#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <print>
#include "ecs/world.hpp"

struct Transform {
    float_t x, y, z;
};

struct RigidBody {
    float speed;
    float acceleration;
};

int main() {
    sf::RenderWindow window { sf::VideoMode{{800, 600}}, "Physics Engine"};
    sf::CircleShape circle { 10.0f };

    ECS::World world { };

    ECS::Entity e = world.make_entity();

    Transform test { 10, 20, 30}; 
    // world.add_component<Transform>(e, Transform {1, 2, 3});
    world.add_component<Transform>(e, test);
    auto t = world.get_component<Transform>(e)->get();

    std::println("{}, {}, {}", t.x, t.y, t.z);

    if(!world.get_component<RigidBody>(e)) {
        std::println("The entity currently does not have a rigid body component");
    }

    if(!world.remove_component<Transform>(e)) {
        std::println("Failed to remove component");
    }

    world.add_component<Transform>(e, Transform {1, 2, 3});
    world.add_component<RigidBody>(e, RigidBody {0, 0});

    auto t2 = world.get_component<Transform>(e)->get();
    auto rb = world.get_component<RigidBody>(e)->get();
    std::println("{}, {}, {}", t2.x, t2.y, t2.z);
    std::println("{}, {}", rb.speed, rb.acceleration);

    world.remove_entity(e);

    if(!world.get_component<Transform>(e)) {
        std::println("Entity successfully destroyed");
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if(event->is<sf::Event::Closed>()) window.close();
        }
        
        window.draw(circle);
        window.display();
    }
}

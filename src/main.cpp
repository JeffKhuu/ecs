#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>

int main() {
    sf::RenderWindow window { sf::VideoMode{{800, 600}}, "Physics Engine"};
    sf::CircleShape circle { 10.0f };

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if(event->is<sf::Event::Closed>()) window.close();
        }
        
        window.draw(circle);
        window.display();
    }
}

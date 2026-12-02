
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Block Dodge"
    );

    window.setFramerateLimit(60);

    // Create player
    sf::RectangleShape player({80.f, 30.f});
    player.setFillColor(sf::Color::Green);
    player.setPosition({600.f, 650.f});

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear(sf::Color::Black);
        window.draw(player);
        window.display();
    }

    return 0;
}

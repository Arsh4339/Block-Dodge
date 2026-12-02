
#include <SFML/Graphics.hpp>
#include <algorithm>

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Block Dodge"
    );

    window.setFramerateLimit(60);

    // Player settings
    sf::RectangleShape player({80.f, 30.f});
    player.setFillColor(sf::Color::Green);
    player.setPosition({600.f, 650.f});

    float playerSpeed = 500.f;
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        // Player movement
        float x = player.getPosition().x;

        if (window.hasFocus())
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            {
                x -= playerSpeed * dt;
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            {
                x += playerSpeed * dt;
            }
        }

        // Keep player inside the window
        x = std::clamp(x, 0.f, 1200.f);
        player.setPosition({x, 650.f});

        window.clear(sf::Color::Black);
        window.draw(player);
        window.display();
    }

    return 0;
}

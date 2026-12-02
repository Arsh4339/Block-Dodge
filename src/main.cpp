
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <ctime>

struct FallingBlock
{
    sf::RectangleShape shape;
    float speed;
};

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Block Dodge"
    );

    window.setFramerateLimit(60);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Player
    sf::RectangleShape player({80.f, 30.f});
    player.setFillColor(sf::Color::Green);
    player.setPosition({600.f, 650.f});

    float playerSpeed = 500.f;

    // Falling blocks
    std::vector<FallingBlock> blocks;

    float spawnTimer = 0.f;
    float spawnInterval = 0.8f;
    float gravity = 180.f;

    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = std::min(clock.restart().asSeconds(), 0.05f);

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        if (!window.isOpen())
            break;

        // Player movement
        float x = player.getPosition().x;

        if (window.hasFocus())
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
                x -= playerSpeed * dt;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
                x += playerSpeed * dt;
        }

        x = std::clamp(x, 0.f, 1200.f);
        player.setPosition({x, 650.f});

        // Spawn new blocks
        spawnTimer += dt;

        if (spawnTimer >= spawnInterval)
        {
            FallingBlock block;

            block.shape.setSize({50.f, 50.f});
            block.shape.setFillColor(sf::Color::Red);

            float randomX = static_cast<float>(
                std::rand() % 1231
            );

            block.shape.setPosition({randomX, -50.f});
            block.speed = 150.f;

            blocks.push_back(block);

            spawnTimer = 0.f;
        }

        // Apply gravity
        for (auto& block : blocks)
        {
            block.speed += gravity * dt;

            block.shape.move({
                0.f, block.speed * dt
            });
        }

        // Remove blocks outside the screen
        blocks.erase(
            std::remove_if(
                blocks.begin(),
                blocks.end(),
                [](const FallingBlock& block)
                {
                    return block.shape.getPosition().y > 720.f;
                }
            ),
            blocks.end()
        );

        // Draw game
        window.clear(sf::Color::Black);

        window.draw(player);

        for (const auto& block : blocks)
        {
            window.draw(block.shape);
        }

        window.display();
    }

    return 0;
}

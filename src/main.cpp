
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>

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

    // Game variables
    std::vector<FallingBlock> blocks;

    float spawnTimer = 0.f;
    float spawnInterval = 0.8f;
    float gravity = 180.f;
    float survivalTime = 0.f;

    int score = 0;
    bool gameOver = false;

    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = std::min(
            clock.restart().asSeconds(), 0.05f
        );

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (!window.isOpen())
            break;

        // Restart game
        if (gameOver && window.hasFocus() &&
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
        {
            blocks.clear();
            player.setPosition({600.f, 650.f});

            spawnTimer = 0.f;
            survivalTime = 0.f;
            score = 0;
            gameOver = false;
        }

        if (!gameOver)
        {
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

            // Score
            survivalTime += dt;
            score = static_cast<int>(survivalTime * 10);

            // Spawn blocks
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

            // Gravity and collision
            for (auto& block : blocks)
            {
                block.speed += gravity * dt;

                block.shape.move({
                    0.f, block.speed * dt
                });

                if (player.getGlobalBounds().findIntersection(
                    block.shape.getGlobalBounds()))
                {
                    gameOver = true;
                    break;
                }
            }

            // Remove blocks outside screen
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
        }

        // Display score and game status
        if (gameOver)
        {
            window.setTitle(
                "GAME OVER | Score: " +
                std::to_string(score) +
                " | Press R to Restart"
            );

            window.clear(sf::Color(80, 0, 0));
        }
        else
        {
            window.setTitle(
                "Block Dodge | Score: " +
                std::to_string(score)
            );

            window.clear(sf::Color::Black);
        }

        window.draw(player);

        for (const auto& block : blocks)
        {
            window.draw(block.shape);
        }

        window.display();
    }

    return 0;
}


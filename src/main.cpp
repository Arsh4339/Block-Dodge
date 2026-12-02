
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>

enum class GameState
{
    Menu,
    Playing,
    Paused,
    GameOver
};

struct FallingBlock
{
    sf::RectangleShape shape;
    float speed;
};

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1920, 1080}),
        "Block Dodge"
    );

    window.setFramerateLimit(60);
    window.setView(sf::View(
    sf::FloatRect({0.f, 0.f}, {1280.f, 720.f})
));
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    sf::Font font;

    if (!font.openFromFile("assets/DejaVuSans.ttf"))
        return 1;

    GameState state = GameState::Menu;

    sf::RectangleShape player({80.f, 30.f});
    player.setFillColor(sf::Color::Green);
    player.setPosition({600.f, 650.f});

    std::vector<FallingBlock> blocks;

    float spawnTimer = 0.f;
    float survivalTime = 0.f;
    float playerSpeed = 500.f;
    float gravity = 180.f;

    int score = 0;
    int highScore = 0;
    std::ifstream saveFile("highscore.txt");

if (saveFile.is_open())
{
    saveFile >> highScore;
    saveFile.close();
}

    sf::Clock clock;

    // Reset game variables
    auto restartGame = [&]()
    {
        blocks.clear();
        player.setPosition({600.f, 650.f});
        spawnTimer = 0.f;
        survivalTime = 0.f;
        score = 0;
        state = GameState::Playing;
    };

    // Display centred text
    auto drawText = [&](const std::string& message,
                        unsigned size, float y,
                        sf::Color colour)
    {
        sf::Text text(font, message, size);
        text.setFillColor(colour);

        auto bounds = text.getLocalBounds();

        text.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });

        text.setPosition({640.f, y});
        window.draw(text);
    };

    while (window.isOpen())
    {
        float dt = std::min(
            clock.restart().asSeconds(), 0.05f
        );

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>())
            {
                if (state == GameState::Menu)
                {
                    if (key->code == sf::Keyboard::Key::Enter)
                        restartGame();

                    if (key->code == sf::Keyboard::Key::Escape)
                        window.close();
                }
                else if (state == GameState::Playing)
                {
                    if (key->code == sf::Keyboard::Key::Escape)
                        state = GameState::Paused;
                }
                else if (state == GameState::Paused)
                {
                    if (key->code == sf::Keyboard::Key::Enter)
                        state = GameState::Playing;

                    if (key->code == sf::Keyboard::Key::R)
                        restartGame();

                    if (key->code == sf::Keyboard::Key::M)
                        state = GameState::Menu;
                }
                else if (state == GameState::GameOver)
                std::ofstream saveFile("highscore.txt");

if (saveFile.is_open())
{
    saveFile << highScore;
    saveFile.close();
}
                {
                    if (key->code == sf::Keyboard::Key::R)
                        restartGame();

                    if (key->code == sf::Keyboard::Key::M)
                        state = GameState::Menu;
                }
            }
        }

        if (!window.isOpen())
            break;

        // Update gameplay
        if (state == GameState::Playing)
        {
            float x = player.getPosition().x;

            if (window.hasFocus())
            {
                if (sf::Keyboard::isKeyPressed(
                    sf::Keyboard::Key::Left))
                    x -= playerSpeed * dt;

                if (sf::Keyboard::isKeyPressed(
                    sf::Keyboard::Key::Right))
                    x += playerSpeed * dt;
            }

            x = std::clamp(x, 0.f, 1200.f);
            player.setPosition({x, 650.f});

            survivalTime += dt;
            score = static_cast<int>(survivalTime * 10);

            highScore = std::max(highScore, score);

            spawnTimer += dt;

            if (spawnTimer >= 0.8f)
            {
                FallingBlock block;

                block.shape.setSize({50.f, 50.f});
                block.shape.setFillColor(sf::Color::Red);

                block.shape.setPosition({
                    static_cast<float>(std::rand() % 1231),
                    -50.f
                });

                block.speed = 150.f;
                blocks.push_back(block);

                spawnTimer = 0.f;
            }

            for (auto& block : blocks)
            {
                block.speed += gravity * dt;

                block.shape.move({
                    0.f, block.speed * dt
                });

                if (player.getGlobalBounds().findIntersection(
                    block.shape.getGlobalBounds()))
                {
                    state = GameState::GameOver;
                    break;
                }
            }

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

        // Draw screens
        window.clear(sf::Color(18, 18, 18));

        if (state == GameState::Menu)
        {
            drawText("BLOCK DODGE", 70, 150,
                     sf::Color::Green);

            drawText("Avoid the falling blocks", 28, 230,
                     sf::Color::White);

            drawText("ENTER - Play", 36, 350,
                     sf::Color::White);

            drawText("ESC - Exit", 36, 420,
                     sf::Color::White);

            drawText("High Score: " +
                     std::to_string(highScore),
                     26, 550, sf::Color::Yellow);
        }
        else if (state == GameState::Playing)
        {
            window.draw(player);

            for (const auto& block : blocks)
                window.draw(block.shape);

            drawText("Score: " + std::to_string(score),
                     26, 30, sf::Color::White);
        }
        else if (state == GameState::Paused)
        {
            drawText("PAUSED", 65, 160,
                     sf::Color::Yellow);

            drawText("ENTER - Resume", 32, 300,
                     sf::Color::White);

            drawText("R - Restart", 32, 370,
                     sf::Color::White);

            drawText("M - Main Menu", 32, 440,
                     sf::Color::White);
        }
        else if (state == GameState::GameOver)
        {
            drawText("GAME OVER", 70, 150,
                     sf::Color::Red);

            drawText("Score: " + std::to_string(score),
                     36, 270, sf::Color::White);

            drawText("High Score: " +
                     std::to_string(highScore),
                     30, 330, sf::Color::Yellow);

            drawText("R - Restart", 32, 450,
                     sf::Color::White);

            drawText("M - Main Menu", 32, 520,
                     sf::Color::White);
        }

        window.display();
    }

    return 0;
}

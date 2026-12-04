
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <vector>
#include <random>
#include <string>
#include <fstream>
#include <iostream>

constexpr float WIDTH = 1280.f;
constexpr float HEIGHT = 720.f;
constexpr float PLAYER_SPEED = 500.f;
constexpr float GRAVITY = 180.f;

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
    float speed = 150.f;
};

int loadHighScore()
{
    int score = 0;
    std::ifstream file("highscore.txt");
    file >> score;
    return std::max(0, score);
}

void saveHighScore(int score)
{
    std::ofstream file("highscore.txt");

    if (file.is_open())
        file << score;
}

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({960, 540}),
        "Block Dodge",
        sf::Style::Titlebar | sf::Style::Close
    );

    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    window.setView(sf::View(
        sf::FloatRect({0.f, 0.f}, {WIDTH, HEIGHT})
    ));

    sf::Font font;

    if (!font.openFromFile("assets/DejaVuSans.ttf"))
    {
        std::cerr << "Could not load font\n";
        return 1;
    }

    std::mt19937 generator(std::random_device{}());

    std::uniform_real_distribution<float> randomX(
        0.f, WIDTH - 50.f
    );

    GameState state = GameState::Menu;

    sf::RectangleShape player({80.f, 30.f});
    player.setFillColor(sf::Color(40, 220, 100));
    player.setPosition({600.f, 650.f});

    std::vector<FallingBlock> blocks;

    float spawnTimer = 0.f;
    float survivalTime = 0.f;

    int score = 0;
    int highScore = loadHighScore();

    sf::Clock clock;

    auto restartGame = [&]()
    {
        saveHighScore(highScore);

        blocks.clear();
        player.setPosition({600.f, 650.f});

        spawnTimer = 0.f;
        survivalTime = 0.f;
        score = 0;

        state = GameState::Playing;
    };

    auto returnToMenu = [&]()
    {
        saveHighScore(highScore);
        state = GameState::Menu;
    };

    auto drawText = [&](const std::string& message,
                        unsigned int size,
                        float y,
                        sf::Color colour)
    {
        sf::Text text(font, message, size);
        text.setFillColor(colour);

        auto bounds = text.getLocalBounds();

        text.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });

        text.setPosition({WIDTH / 2.f, y});

        window.draw(text);
    };

    auto drawButton = [&](const std::string& message,
                          float y)
    {
        sf::RectangleShape button({420.f, 60.f});

        button.setOrigin({210.f, 30.f});
        button.setPosition({WIDTH / 2.f, y});

        button.setFillColor(sf::Color(35, 42, 48));
        button.setOutlineColor(sf::Color(65, 80, 90));
        button.setOutlineThickness(2.f);

        window.draw(button);

        drawText(message, 26, y, sf::Color::White);
    };

    auto drawBackground = [&]()
    {
        window.clear(sf::Color(15, 19, 25));

        for (int x = 0; x < 1280; x += 80)
        {
            sf::RectangleShape line({1.f, HEIGHT});
            line.setPosition({static_cast<float>(x), 0.f});
            line.setFillColor(sf::Color(25, 30, 37));
            window.draw(line);
        }

        for (int y = 0; y < 720; y += 80)
        {
            sf::RectangleShape line({WIDTH, 1.f});
            line.setPosition({0.f, static_cast<float>(y)});
            line.setFillColor(sf::Color(25, 30, 37));
            window.draw(line);
        }
    };

    while (window.isOpen())
    {
        float dt = std::min(
            clock.restart().asSeconds(), 0.05f
        );

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                saveHighScore(highScore);
                window.close();
            }

            if (event->is<sf::Event::FocusLost>() &&
                state == GameState::Playing)
            {
                state = GameState::Paused;
            }

            // Keyboard input
            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>())
            {
                using Key = sf::Keyboard::Key;

                if (state == GameState::Menu)
                {
                    if (key->code == Key::Enter)
                        restartGame();

                    else if (key->code == Key::Escape)
                        window.close();
                }

                else if (state == GameState::Playing)
                {
                    if (key->code == Key::Escape)
                        state = GameState::Paused;
                }

                else if (state == GameState::Paused)
                {
                    if (key->code == Key::Enter)
                        state = GameState::Playing;

                    else if (key->code == Key::R)
                        restartGame();

                    else if (key->code == Key::M)
                        returnToMenu();
                }

                else if (state == GameState::GameOver)
                {
                    if (key->code == Key::R)
                        restartGame();

                    else if (key->code == Key::M)
                        returnToMenu();
                }
            }

            // Controller input
            if (const auto* button =
                event->getIf<sf::Event::JoystickButtonPressed>())
            {
                if (button->joystickId == 0)
                {
                    if (button->button == 0)
                    {
                        if (state == GameState::Menu ||
                            state == GameState::GameOver)
                        {
                            restartGame();
                        }

                        else if (state == GameState::Paused)
                        {
                            state = GameState::Playing;
                        }
                    }

                    else if (button->button == 1)
                    {
                        if (state == GameState::Playing)
                            state = GameState::Paused;

                        else if (state == GameState::Paused ||
                                 state == GameState::GameOver)
                            returnToMenu();
                    }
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
                using Key = sf::Keyboard::Key;

                if (sf::Keyboard::isKeyPressed(Key::Left) ||
                    sf::Keyboard::isKeyPressed(Key::A))
                {
                    x -= PLAYER_SPEED * dt;
                }

                if (sf::Keyboard::isKeyPressed(Key::Right) ||
                    sf::Keyboard::isKeyPressed(Key::D))
                {
                    x += PLAYER_SPEED * dt;
                }

                if (sf::Joystick::isConnected(0) &&
                    sf::Joystick::hasAxis(
                        0, sf::Joystick::Axis::X))
                {
                    float axis =
                        sf::Joystick::getAxisPosition(
                            0, sf::Joystick::Axis::X
                        );

                    if (axis < -20.f || axis > 20.f)
                    {
                        x += (axis / 100.f) *
                             PLAYER_SPEED * dt;
                    }
                }
            }

            x = std::clamp(x, 0.f, WIDTH - 80.f);

            player.setPosition({x, 650.f});

            // Score and difficulty
            survivalTime += dt;

            score = static_cast<int>(
                survivalTime * 10.f
            );

            highScore = std::max(highScore, score);

            float spawnInterval = std::max(
                0.30f,
                0.85f - survivalTime * 0.008f
            );

            spawnTimer += dt;

            // Spawn obstacles
            if (spawnTimer >= spawnInterval)
            {
                FallingBlock block;

                block.shape.setSize({50.f, 50.f});

                block.shape.setFillColor(
                    sf::Color(235, 65, 65)
                );

                block.shape.setPosition({
                    randomX(generator), -50.f
                });

                block.speed = 150.f +
                    std::min(survivalTime * 3.f, 250.f);

                blocks.push_back(block);

                spawnTimer -= spawnInterval;
            }

            // Physics and collision detection
            for (auto& block : blocks)
            {
                block.speed += GRAVITY * dt;

                block.shape.move({
                    0.f, block.speed * dt
                });

                if (player.getGlobalBounds().findIntersection(
                    block.shape.getGlobalBounds()))
                {
                    state = GameState::GameOver;

                    saveHighScore(highScore);

                    break;
                }
            }

            // Remove unused obstacles
            blocks.erase(
                std::remove_if(
                    blocks.begin(),
                    blocks.end(),
                    [](const FallingBlock& block)
                    {
                        return block.shape.getPosition().y
                               > HEIGHT;
                    }
                ),
                blocks.end()
            );
        }

        drawBackground();

        // Main menu
        if (state == GameState::Menu)
        {
            drawText(
                "BLOCK DODGE", 76, 130,
                sf::Color(40, 220, 100)
            );

            drawText(
                "Survive the falling blocks", 28, 210,
                sf::Color::White
            );

            drawButton("ENTER - Play", 320);
            drawButton("ESC - Exit", 400);

            drawText(
                "High Score: " + std::to_string(highScore),
                30, 510, sf::Color::Yellow
            );

            drawText(
                "Move using Left / Right or A / D",
                22, 620, sf::Color(160, 170, 180)
            );
        }

        // Gameplay
        else if (state == GameState::Playing)
        {
            sf::RectangleShape ground({WIDTH, 4.f});

            ground.setPosition({0.f, 690.f});
            ground.setFillColor(sf::Color(60, 70, 80));

            window.draw(ground);
            window.draw(player);

            for (const auto& block : blocks)
                window.draw(block.shape);

            drawText(
                "Score: " + std::to_string(score),
                30, 35, sf::Color::White
            );

            drawText(
                "Best: " + std::to_string(highScore),
                20, 75, sf::Color::Yellow
            );
        }

        // Pause menu
        else if (state == GameState::Paused)
        {
            drawText(
                "PAUSED", 70, 140,
                sf::Color::Yellow
            );

            drawButton("ENTER - Resume", 280);
            drawButton("R - Restart", 370);
            drawButton("M - Main Menu", 460);
        }

        // Game over screen
        else if (state == GameState::GameOver)
        {
            drawText(
                "GAME OVER", 76, 140,
                sf::Color(235, 65, 65)
            );

            drawText(
                "Score: " + std::to_string(score),
                40, 250, sf::Color::White
            );

            drawText(
                "High Score: " + std::to_string(highScore),
                30, 320, sf::Color::Yellow
            );

            drawButton("R - Restart", 440);
            drawButton("M - Main Menu", 530);
        }

        window.display();
    }

    saveHighScore(highScore);

    return 0;
}

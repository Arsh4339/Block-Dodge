
#include <emscripten.h>
#include <vector>
#include <algorithm>
#include <cstdlib>

struct Block
{
    float x;
    float y;
    float speed;
};

std::vector<Block> blocks;

float playerX = 440;
float timer = 0;
float survival = 0;

int score = 0;
int highScore = 0;

// 0 = Menu, 1 = Playing
// 2 = Paused, 3 = Game Over
int state = 0;

bool left = false;
bool right = false;

extern "C"
{
    EMSCRIPTEN_KEEPALIVE
    void restart()
    {
        blocks.clear();
        playerX = 440;
        timer = 0;
        survival = 0;
        score = 0;
        left = false;
        right = false;
        state = 1;
    }

    EMSCRIPTEN_KEEPALIVE
    void setKey(int key, int pressed)
    {
        if (key == 37 || key == 65)
            left = pressed;

        if (key == 39 || key == 68)
            right = pressed;

        if (!pressed)
            return;

        if (key == 13)
        {
            if (state == 0)
                restart();
            else if (state == 2)
                state = 1;
        }

        if (key == 27 && state == 1)
            state = 2;

        if (key == 82 &&
            (state == 2 || state == 3))
            restart();

        if (key == 77 &&
            (state == 2 || state == 3))
            state = 0;
    }

    EMSCRIPTEN_KEEPALIVE
    void setHighScore(int value)
    {
        highScore = value;
    }

    EMSCRIPTEN_KEEPALIVE
    void update(float dt)
    {
        if (state != 1)
            return;

        dt = std::min(dt, 0.05f);

        if (left)
            playerX -= 380 * dt;

        if (right)
            playerX += 380 * dt;

        playerX = std::clamp(
            playerX, 0.f, 880.f
        );

        survival += dt;
        score = static_cast<int>(survival * 10);

        highScore = std::max(highScore, score);

        timer += dt;

        float interval = std::max(
            0.3f, 0.8f - survival * 0.008f
        );

        if (timer >= interval)
        {
            blocks.push_back({
                static_cast<float>(rand() % 921),
                -40.f,
                120.f + std::min(survival * 3, 200.f)
            });

            timer -= interval;
        }

        for (auto& block : blocks)
        {
            block.speed += 140 * dt;
            block.y += block.speed * dt;

            if (playerX < block.x + 40 &&
                playerX + 80 > block.x &&
                490 < block.y + 40 &&
                515 > block.y)
            {
                state = 3;
                break;
            }
        }

        blocks.erase(
            std::remove_if(
                blocks.begin(),
                blocks.end(),
                [](const Block& b)
                {
                    return b.y > 540;
                }
            ),
            blocks.end()
        );
    }

    EMSCRIPTEN_KEEPALIVE
    int getState() { return state; }

    EMSCRIPTEN_KEEPALIVE
    int getScore() { return score; }

    EMSCRIPTEN_KEEPALIVE
    int getHighScore() { return highScore; }

    EMSCRIPTEN_KEEPALIVE
    float getPlayerX() { return playerX; }

    EMSCRIPTEN_KEEPALIVE
    int getBlockCount() { return blocks.size(); }

    EMSCRIPTEN_KEEPALIVE
    float getBlockX(int i) { return blocks[i].x; }

    EMSCRIPTEN_KEEPALIVE
    float getBlockY(int i) { return blocks[i].y; }
}

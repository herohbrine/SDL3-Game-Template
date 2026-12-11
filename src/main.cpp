#include <game/game.hpp>

constexpr int windowWidth = 1920;
constexpr int windowHeight = 1080;
constexpr int virtualWidth = 1920;
constexpr int virtualHeight = 1080;

int main() {

    GameInstance game;

    if (!game.init(
        windowWidth,
        windowHeight,
        virtualWidth,
        virtualHeight
    ))
    {
        return -1;
    }

    while (game.isRunning()) {
        game.run();
    }

    return 0;
}
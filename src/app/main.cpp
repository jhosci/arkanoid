// at last, the greatest invention
#include "Game.h"
#include <iostream>

int main() {
    // std tryexcept syntax, now catches only font import failure
    try {
        Game game;
        return game.run();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
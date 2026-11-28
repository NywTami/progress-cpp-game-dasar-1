#include "Game.h"
#include "Utils.h"
#include <iostream>

int main() {
    Utils::clearScreen();
    
    try {
        Game game;
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        Utils::pause();
        return 1;
    }
    
    return 0;
}

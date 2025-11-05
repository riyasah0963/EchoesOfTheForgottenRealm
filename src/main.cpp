#include "GameEngine.h"
#include <iostream>

int main() {
    try {
        GameEngine game;
        game.startGame();
        
        while (game.isGameRunning()) {
            game.gameLoop();
        }
        
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
}
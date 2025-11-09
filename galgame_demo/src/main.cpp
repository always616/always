#include "Game.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Game game;
    
    if (game.Initialize()) {
        game.Run();
    } else {
        std::cerr << "游戏初始化失败!" << std::endl;
        return -1;
    }
    
    return 0;
}
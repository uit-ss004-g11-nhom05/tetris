#pragma once

#include "Board.h"
#include "Block.h"
#include "GameStats.h"
#include "Renderer.h"

#include <memory>


class Game {
private:
    Board board;
    Renderer renderer;
    GameStats stats;
    std::unique_ptr<Block> currentBlock;
    int x = 5;
    int y = 1;

    void spawnBlock();
    void handleInput(char key);
    void stepDown();

public:
    void run();
};

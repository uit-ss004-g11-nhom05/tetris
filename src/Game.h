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
    std::unique_ptr<Block> nextBlock;
    int x = 5;
    int y = 1;

    void spawnBlock();
    void handleInput(char key);

public:
    void run();
};

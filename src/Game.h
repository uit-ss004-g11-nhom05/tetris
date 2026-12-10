#pragma once

#include "Board.h"
#include "Block.h"
#include "Renderer.h"

#include <memory>


class Game {
private:
    Board board;
    Renderer renderer;
    std::unique_ptr<Block> currentBlock;
    int x = 5;
    int y = 1;
    int dropDelay = 500;

    static constexpr int minDropDelay = 100;
    static constexpr int speedUpStep = 50;

    void spawnBlock();
    void handleInput(char key);

public:
    void run();
};

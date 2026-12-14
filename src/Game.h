#pragma once

#include "Board.h"
#include "Block.h"
#include "GameStats.h"
#include "HighScores.h"
#include "Renderer.h"

#include <memory>


class Game {
private:
    Board board;
    Renderer renderer;
    GameStats stats;
    HighScores highScores;
    std::unique_ptr<Block> currentBlock;
    std::unique_ptr<Block> nextBlock;
    int x = 5;
    int y = 1;
    bool isPaused = false;

    void spawnBlock();
    void handleInput(char key);
    void showStartScreen();
    void showResults();
    void play();
    void togglePause();
    void showPauseScreen();

public:
    void run();
};

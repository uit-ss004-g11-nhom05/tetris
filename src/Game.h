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
    bool gameOver = false;

    bool spawnBlock(); // return true nếu spawn thành công, false nếu game over
    void handleInput(char key);
    bool showStartScreen();
    void showResults();
    void play();
    void togglePause();
    void showPauseScreen();
    void reset();

public:
    void run();
};

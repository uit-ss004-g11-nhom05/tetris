#include "Game.h"

#include "Block.h"

#include <chrono>
#include <conio.h>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

using namespace std;

namespace {
    const char blockShapes[7][BlockSize][BlockSize] = {
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},

        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},

        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},

        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},

        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},

        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},

        {{' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}}
    };

    unique_ptr<Block> createBlock(int blockType) {
        if (blockType == 1)
            return make_unique<OBlock>(blockShapes[blockType]);

        return make_unique<Block>(blockShapes[blockType]);
    }
}

void Game::spawnBlock() {
    const int blockCount = sizeof(blockShapes) / sizeof(blockShapes[0]);
    const int blockType = rand() % blockCount;

    currentBlock = createBlock(blockType);

    x = 5;
    y = 1;
}

void Game::handleInput(char key) {
    const char (*shape)[BlockSize] = currentBlock->getShape();

    if (key == 'a' && board.isValidPlacement(shape, x - 1, y))
        --x;
    if (key == 'd' && board.isValidPlacement(shape, x + 1, y))
        ++x;
    if (key == 'x' && board.isValidPlacement(shape, x, y + 1))
        ++y;
    if (key == 'w')
        currentBlock->rotate(board, x, y);
}

void Game::showStartScreen() {
    highScores.load();
    renderer.drawStartScreen(highScores);
    getch();
}

// Hiện điểm khi kết thúc ván; lọt top 5 thì hỏi tên và lưu vào highscore.txt.
void Game::showResults() {
    while (kbhit())
        getch();

    const int score = stats.getScore();
    const bool newHighScore = highScores.qualifies(score);

    renderer.drawGameOver(score, newHighScore);

    if (newHighScore) {
        string name;
        getline(cin, name);

        highScores.add(name, score);
        highScores.save();
    }

    renderer.drawResults(highScores);
    getch();
}

void Game::run() {
    showStartScreen();
    spawnBlock();

    while (true) {
        if (kbhit()) {
            const char key = getch();

            if (key == 'q')
                break;

            handleInput(key);
        }

        const char (*shape)[BlockSize] = currentBlock->getShape();

        if (board.isValidPlacement(shape, x, y + 1)) {
            ++y;
        } else {
            board.placeBlock(*currentBlock, x, y);

            const int linesRemoved = board.removeLines();
            stats.addClearedLines(linesRemoved);

            spawnBlock();
        }

        renderer.draw(board, *currentBlock, x, y, stats);
        this_thread::sleep_for(chrono::milliseconds(stats.getDropDelay()));
    }

    showResults();
}

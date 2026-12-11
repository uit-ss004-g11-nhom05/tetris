#include "Game.h"

#include "Block.h"

#include <chrono>
#include <conio.h>
#include <cstdlib>
#include <iostream>
#include <memory>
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

// Trọng lực: khối rơi xuống 1 ô, chạm đáy thì cố định, xoá dòng và sinh khối mới.
void Game::stepDown() {
    const char (*shape)[BlockSize] = currentBlock->getShape();

    if (board.isValidPlacement(shape, x, y + 1)) {
        ++y;
        return;
    }

    board.placeBlock(*currentBlock, x, y);

    const int linesRemoved = board.removeLines();
    stats.addClearedLines(linesRemoved);

    spawnBlock();
}

void Game::run() {
    spawnBlock();

    while (true) {
        if (kbhit()) {
            const char key = getch();

            if (key == 'q')
                break;

            handleInput(key);
        }

        stepDown();

        renderer.draw(board, *currentBlock, x, y, stats);
        this_thread::sleep_for(chrono::milliseconds(stats.getDropDelay()));
    }
}

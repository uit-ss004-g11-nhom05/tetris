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

    unique_ptr<Block> createRandomBlock() {
        const int blockCount = sizeof(blockShapes) / sizeof(blockShapes[0]);

        return createBlock(rand() % blockCount);
    }
}

// Khối tiếp theo được chuẩn bị sẵn để hiển thị ở ô NEXT.
void Game::spawnBlock() {
    if (!nextBlock)
        nextBlock = createRandomBlock();

    currentBlock = std::move(nextBlock);
    nextBlock = createRandomBlock();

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

void Game::run() {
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

        renderer.draw(board, *currentBlock, x, y, *nextBlock, stats);
        this_thread::sleep_for(chrono::milliseconds(stats.getDropDelay()));
    }
}

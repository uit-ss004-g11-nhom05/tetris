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
    using clock = chrono::steady_clock;

    spawnBlock();

    auto lastDrop = clock::now();
    bool needRedraw = true;

    while (true) {
        while (kbhit()) { // đọc hết phím đang chờ.

            const char key = getch();

            if (key == 'q')
                return;

            handleInput(key);
            needRedraw = true;
        }

        // khối rơi sau khi hết thời gian lơ lửng theo level hiện tại.
        const auto now = clock::now();
        const auto delay = chrono::milliseconds(stats.getDropDelay());
        if (now - lastDrop >= delay) {
          lastDrop += delay; // giữ chu kỳ, = now sẽ làm time drift

          // trong trường hợp game tạm treo vì một lý do nào đó, khi quay lại mà quá 1 nhịp: bỏ phần nợ, không rơi bù.
          if (now - lastDrop >= delay)
            lastDrop = now;

            const char (*shape)[BlockSize] = currentBlock->getShape();

            if (board.isValidPlacement(shape, x, y + 1)) {
                ++y;
            } else {
                board.placeBlock(*currentBlock, x, y);

                const int linesRemoved = board.removeLines();
                stats.addClearedLines(linesRemoved);

                spawnBlock();
            }

            needRedraw = true;
        }

        if (needRedraw) {
            renderer.draw(board, *currentBlock, x, y, *nextBlock, stats);
            needRedraw = false;
        }
        this_thread::sleep_for(chrono::milliseconds(10));
    }
}

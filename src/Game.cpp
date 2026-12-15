#include "Game.h"

#include "Block.h"
#include "Audio.h"

#include <cctype>
#include <chrono>
#include <conio.h>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <cstring>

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
bool Game::spawnBlock() {
    if (!nextBlock)
        nextBlock = createRandomBlock();

    currentBlock = std::move(nextBlock);
    nextBlock = createRandomBlock();

    x = 5;
    y = 1;

    return board.isValidPlacement(currentBlock->getShape(), x, y);
}

void Game::handleInput(char key) {
    if (key == 'p' || key == 'P') {
        paused = !paused;
        return;
    }
    if (paused)
        return;
    const char (*shape)[BlockSize] = currentBlock->getShape();

    if (key == 'a' && board.isValidPlacement(shape, x - 1, y)) {
        --x;
        Audio::playMove();
    }

    if (key == 'd' && board.isValidPlacement(shape, x + 1, y)) {
        ++x;
        Audio::playMove();
    }

    if (key == 'x' && board.isValidPlacement(shape, x, y + 1))
        ++y; // rơi nhanh không kêu, tránh ồn khi giữ phím

    if (key == 'w') {
        char before[BlockSize][BlockSize];
        std::memcpy(before, shape, sizeof(before));

        currentBlock->rotate(board, x, y);

        if (std::memcmp(before, currentBlock->getShape(), sizeof(before)) != 0)
            Audio::playRotate();
    }
}

bool Game::showStartScreen() {
    highScores.load();
    renderer.drawStartScreen(highScores);
    Audio::playStart();
    while (true) {
        const int key = getch();

        if (key == '\r' || key =='p' || key == 'P')
            return true;
        if (key == 'q' || key == 'Q')
            return false;
    }
}

// Hiện điểm khi kết thúc ván; lọt top 5 thì hỏi tên và lưu vào highscore.txt.
void Game::showResults() {
    while (kbhit())
        getch();

    const int score = stats.getScore();
    const bool newHighScore = highScores.qualifies(score);

    renderer.drawGameOver(score, newHighScore);

    bool saved = true;

    if (newHighScore) {
        string name;
        getline(cin, name);

        highScores.add(name, score);
        saved = highScores.save();
    }

    renderer.drawResults(highScores, saved);
}

void Game::reset() {
    board.reset();
    stats.reset();
    currentBlock.reset();
    nextBlock.reset();
    x = 5;
    y = 1;
}

void Game::run() {
    if (!showStartScreen())
        return;

    while (true) {
        gameOver = false;
        play();

        if (!gameOver) // thoát giữa ván bằng 'q'
            break;

        showResults();

        if (!renderer.askRestart()) // R?
            break;

        reset(); // reset board + stats
    }
}

void Game::play() {
    using clock = chrono::steady_clock;

    spawnBlock(); // bàn trống nên luôn spawn được

    auto lastDrop = clock::now();
    bool needRedraw = true;

    while (true) {
        while (kbhit()) { // đọc hết phím đang chờ.

            const bool wasPaused = paused;

            const int key = getch();

            if (key == 0 || key == 224) { // mã thật nằm ở lần getch() thứ hai
                switch (getch()) {
                    case 75: handleInput('a'); break; // left arrow
                    case 77: handleInput('d'); break; // right arrow
                    case 72: handleInput('w'); break; // up arrow
                    case 80: handleInput('x'); break; // down arrow
                }
            } else {
                const char c = static_cast<char>(tolower(key)); // nhận cả phím hoa
                if (c == 'q')
                    return;

                handleInput(c);
            }

            if (wasPaused && !paused)
                lastDrop = clock::now();

            needRedraw = true;
        }

        // khối rơi sau khi hết thời gian lơ lửng theo level hiện tại.
        const auto now = clock::now();
        const auto delay = chrono::milliseconds(stats.getDropDelay());
        if (!paused && now - lastDrop >= delay) {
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

                if (linesRemoved > 0)
                    Audio::playClearLine();

                if (!spawnBlock()) {
                    // block out: khối mới không còn chỗ -> ẩn nó đi, chỉ hiện đống gạch
                    renderer.draw(board, *currentBlock, x, -BlockSize, *nextBlock, stats, paused);
                    Audio::playGameOver();
                    this_thread::sleep_for(chrono::milliseconds(800));
                    gameOver = true;
                    return;
                }
            }

            needRedraw = true;
        }

        if (needRedraw) {
            renderer.draw(board, *currentBlock, x, y, *nextBlock, stats, paused);
            needRedraw = false;
        }
        this_thread::sleep_for(chrono::milliseconds(10));
    }
}

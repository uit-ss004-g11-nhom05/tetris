#include "Renderer.h"

#include "Block.h"
#include "Board.h"

#include <iostream>
#include <string>
#include <windows.h>

void Renderer::draw(const Board& board, const Block& block, int x, int y) const {
    char screen[H][W];

    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            screen[i][j] = board.cellAt(i, j);

    const char (*shape)[BlockSize] = block.getShape();

    for (int i = 0; i < BlockSize; ++i)
        for (int j = 0; j < BlockSize; ++j) {
            if (shape[i][j] == ' ')
                continue;

            const int row = y + i;
            const int col = x + j;

            if (row >= 0 && row < H && col >= 0 && col < W)
                screen[row][col] = shape[i][j];
        }

    std::string frame;
    frame.reserve(H * (W * 2 + 1));

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            frame += screen[i][j];
            frame += screen[i][j];
        }

        frame += '\n';
    }

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(console, COORD{0, 0});

    std::cout << frame;
}

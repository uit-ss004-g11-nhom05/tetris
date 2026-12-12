#include "Board.h"

Board::Board() {
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1)
                cells[i][j] = '#';
            else
                cells[i][j] = ' ';
        }
    }
}

bool Board::isValidPlacement(const char shape[BlockSize][BlockSize], int x, int y) const {
    for (int i = 0; i < BlockSize; ++i) {
        for (int j = 0; j < BlockSize; ++j) {
            if (shape[i][j] == ' ')
                continue;

            const int xt = x + j;
            const int yt = y + i;

            if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1)
                return false;

            if (cells[yt][xt] != ' ')
                return false;
        }
    }

    return true;
}

void Board::placeBlock(const Block& block, int x, int y) {
    const char (*shape)[BlockSize] = block.getShape();

    for (int i = 0; i < BlockSize; ++i) {
        for (int j = 0; j < BlockSize; ++j) {
            if (shape[i][j] != ' ')
                cells[y + i][x + j] = shape[i][j];
        }
    }
}

int Board::removeLines() {
    int linesRemoved = 0;
    int row = H - 2;

    while (row > 0) {
        bool isFull = true;

        for (int col = 1; col < W - 1; ++col) {
            if (cells[row][col] == ' ') {
                isFull = false;
                break;
            }
        }

        if (!isFull) {
            --row;
            continue;
        }

        for (int r = row; r > 1; --r) {
            for (int col = 1; col < W - 1; ++col)
                cells[r][col] = cells[r - 1][col];
        }

        for (int col = 1; col < W - 1; ++col)
            cells[1][col] = ' ';

        ++linesRemoved;
    }

    return linesRemoved;
}

char Board::cellAt(int row, int col) const {
    return cells[row][col];
}

void Board::reset() {
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            cells[i][j] = (i == 0 || i == H - 1 || j == 0 || j == W - 1) ? '#' : ' ';
}

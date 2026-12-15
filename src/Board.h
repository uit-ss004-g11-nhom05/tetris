#pragma once

#include "Block.h"

constexpr int H = 20;
constexpr int W = 15;

class Board {
private:
    char cells[H][W]{};

public:
    Board();

    bool isValidPlacement(const char shape[BlockSize][BlockSize], int x, int y) const;
    void placeBlock(const Block& block, int x, int y);
    int removeLines();

    char cellAt(int row, int col) const;
    void reset();
};

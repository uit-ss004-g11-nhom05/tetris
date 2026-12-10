#pragma once

#include "Block.h"

constexpr int H = 20;
constexpr int W = 15;

class Block;

class Board {
private:
    char cells[H][W]{};

public:
    Board();

    bool isValidPlacement(const char shape[BlockSize][BlockSize], int x, int y) const;
    void placeBlock(const Block& block, int x, int y);
    int removeLines();
    void draw(const Block& currentBlock, int x, int y) const;
};

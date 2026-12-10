#pragma once

class Board;
class Block;

class Renderer {
public:
    void draw(const Board& board, const Block& block, int x, int y) const;
};

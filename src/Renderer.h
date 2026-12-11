#pragma once

class Board;
class Block;
class GameStats;

class Renderer {
public:
    void draw(const Board& board, const Block& block, int x, int y,
              const Block& next, const GameStats& stats) const;
};

#pragma once

class Board;
class Block;
class GameStats;
class HighScores;

class Renderer {
public:
    void draw(const Board& board, const Block& block, int x, int y,
              const Block& next, const GameStats& stats, bool paused) const;

    void drawStartScreen(const HighScores& scores) const;
    void drawGameOver(int score, bool newHighScore) const;
    void drawResults(const HighScores& scores, bool saved) const;

    bool askRestart() const;
};

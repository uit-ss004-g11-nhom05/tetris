#pragma once

// Điểm, số dòng đã xoá, level và tốc độ rơi tương ứng.
class GameStats {
private:
    int score = 0;
    int totalLines = 0;
    int level = 1;

    static constexpr int baseDropDelay = 500;
    static constexpr int minDropDelay = 100;
    static constexpr int speedUpStep = 50;
    static constexpr int linesPerLevel = 5;

public:
    void addClearedLines(int linesRemoved);
    void reset();

    int getScore() const { return score; }
    int getTotalLines() const { return totalLines; }
    int getLevel() const { return level; }
    int getDropDelay() const;
};

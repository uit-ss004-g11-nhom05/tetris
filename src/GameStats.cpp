#include "GameStats.h"

#include <algorithm>

namespace {
    // Điểm theo số dòng xoá cùng lúc: 1/2/3/4 dòng = 100/300/500/800.
    const int lineScores[] = {0, 100, 300, 500, 800};
}

void GameStats::addClearedLines(int linesRemoved) {
    if (linesRemoved <= 0)
        return;

    score += lineScores[std::min(linesRemoved, 4)];
    totalLines += linesRemoved;
    level = 1 + totalLines / linesPerLevel;
}

int GameStats::getDropDelay() const {
    return std::max(minDropDelay, baseDropDelay - (level - 1) * speedUpStep);
}

void GameStats::reset() {
    score = 0;
    totalLines = 0;
    level = 1;
}

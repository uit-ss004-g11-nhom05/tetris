#pragma once

#include <string>
#include <vector>

struct ScoreEntry {
    std::string name;
    int score;
};

// Top điểm cao, đọc và ghi vào file văn bản (mỗi dòng: "<điểm> <tên>").
class HighScores {
private:
    std::string path;
    std::vector<ScoreEntry> entries;

public:
    static constexpr int MaxEntries = 5;
    static constexpr int MaxNameLength = 12;

    explicit HighScores(std::string filePath = "highscore.txt");

    void load();
    bool save() const;

    bool qualifies(int score) const;
    void add(const std::string& name, int score);

    const std::vector<ScoreEntry>& getEntries() const { return entries; }
};

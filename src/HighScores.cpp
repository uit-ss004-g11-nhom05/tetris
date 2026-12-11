#include "HighScores.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <utility>

namespace {
    // Bỏ khoảng trắng hai đầu, cắt còn MaxNameLength ký tự, để trống thì dùng "Player".
    std::string cleanName(const std::string& raw) {
        const size_t first = raw.find_first_not_of(" \t\r\n");

        if (first == std::string::npos)
            return "Player";

        const size_t last = raw.find_last_not_of(" \t\r\n");
        std::string name = raw.substr(first, last - first + 1);

        if (name.size() > static_cast<size_t>(HighScores::MaxNameLength))
            name.resize(HighScores::MaxNameLength);

        return name;
    }
}

HighScores::HighScores(std::string filePath) : path(std::move(filePath)) {}

// File chưa tồn tại thì giữ danh sách rỗng; dòng sai định dạng thì bỏ qua.
void HighScores::load() {
    entries.clear();

    std::ifstream file(path);
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream in(line);
        int score = 0;
        std::string name;

        if (!(in >> score) || score <= 0)
            continue;

        std::getline(in, name);
        add(name, score);
    }
}

bool HighScores::save() const {
    std::ofstream file(path);

    for (const ScoreEntry& entry : entries)
        file << entry.score << ' ' << entry.name << '\n';

    file.close();
    return !file.fail();
}

bool HighScores::qualifies(int score) const {
    if (score <= 0)
        return false;

    return entries.size() < static_cast<size_t>(MaxEntries) || score > entries.back().score;
}

// Chèn theo điểm giảm dần (bằng điểm thì người cũ đứng trước), giữ tối đa MaxEntries.
void HighScores::add(const std::string& name, int score) {
    if (!qualifies(score))
        return;

    const auto pos = std::upper_bound(
        entries.begin(), entries.end(), score,
        [](int value, const ScoreEntry& entry) { return value > entry.score; });

    entries.insert(pos, ScoreEntry{cleanName(name), score});

    if (entries.size() > static_cast<size_t>(MaxEntries))
        entries.pop_back();
}

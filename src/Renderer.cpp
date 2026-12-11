#include "Renderer.h"

#include "Block.h"
#include "Board.h"
#include "GameStats.h"
#include "HighScores.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

namespace {
    constexpr int PanelGap = 3;
    constexpr int PanelWidth = 20;
    constexpr int NextTitleRow = 11;

    constexpr WORD TextColor = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    // Màu nền của từng loại khối; trả về 0 nếu ô không phải khối.
    WORD blockColor(char cell) {
        switch (cell) {
            case 'I': return BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY;
            case 'O': return BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_INTENSITY;
            case 'T': return BACKGROUND_RED | BACKGROUND_BLUE;
            case 'S': return BACKGROUND_GREEN | BACKGROUND_INTENSITY;
            case 'Z': return BACKGROUND_RED | BACKGROUND_INTENSITY;
            case 'J': return BACKGROUND_BLUE | BACKGROUND_INTENSITY;
            case 'L': return BACKGROUND_RED | BACKGROUND_GREEN;
            default:  return 0;
        }
    }

    // Khung hình gồm chữ và màu của từng ký tự.
    struct Frame {
        std::string text;
        std::vector<WORD> colors;

        void append(const std::string& s, WORD color = TextColor) {
            text += s;
            colors.insert(colors.end(), s.size(), color);
        }

        // Mỗi ô rộng 2 ký tự; ô có khối được tô bằng màu nền của loại khối đó.
        void appendCell(char cell) {
            const WORD color = blockColor(cell);

            if (color != 0)
                append("  ", color);
            else
                append(std::string(2, cell));
        }
    };

    std::string panelText(int row, const GameStats& stats) {
        switch (row) {
            case 1:  return "SCORE : " + std::to_string(stats.getScore());
            case 2:  return "LEVEL : " + std::to_string(stats.getLevel());
            case 3:  return "LINES : " + std::to_string(stats.getTotalLines());
            case 5:  return "CONTROLS";
            case 6:  return "A / D : Move";
            case 7:  return "W     : Rotate";
            case 8:  return "X     : Drop faster";
            case 9:  return "Q     : Quit";
            case NextTitleRow: return "NEXT";
            default: return "";
        }
    }

    // Bảng thông tin bên phải bàn chơi, mỗi dòng ứng với một hàng của board.
    void appendPanelLine(Frame& frame, int row, const GameStats& stats, const Block& next) {
        const size_t start = frame.text.size();

        if (row > NextTitleRow && row <= NextTitleRow + BlockSize) {
            const char* shapeRow = next.getShape()[row - NextTitleRow - 1];

            for (int j = 0; j < BlockSize; ++j)
                frame.appendCell(shapeRow[j]);
        } else {
            frame.append(panelText(row, stats));
        }

        // Pad đủ PanelWidth để ghi đè hết ký tự cũ của frame trước.
        const int used = static_cast<int>(frame.text.size() - start);
        frame.append(std::string(std::max(0, PanelWidth - used), ' '));
    }

    // In khung hình theo từng đoạn cùng màu, đổi màu bằng SetConsoleTextAttribute.
    void print(const Frame& frame) {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleCursorPosition(console, COORD{0, 0});

        size_t start = 0;

        for (size_t i = 1; i <= frame.text.size(); ++i) {
            if (i < frame.text.size() && frame.colors[i] == frame.colors[start])
                continue;

            SetConsoleTextAttribute(console, frame.colors[start]);
            std::cout.write(frame.text.data() + start, i - start);
            std::cout.flush();
            start = i;
        }

        SetConsoleTextAttribute(console, TextColor);
    }

    void clearScreen() {
        std::system("cls");
    }

    void printHighScores(const HighScores& scores) {
        std::cout << "HIGH SCORES\n";

        if (scores.getEntries().empty()) {
            std::cout << "  No scores yet\n";
            return;
        }

        int rank = 1;

        for (const ScoreEntry& entry : scores.getEntries()) {
            std::string name = entry.name;
            name.resize(HighScores::MaxNameLength, ' ');

            std::cout << "  " << rank++ << ". " << name << "  " << entry.score << '\n';
        }
    }
}

void Renderer::draw(const Board& board, const Block& block, int x, int y,
                    const Block& next, const GameStats& stats) const {
    char screen[H][W];

    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            screen[i][j] = board.cellAt(i, j);

    const char (*shape)[BlockSize] = block.getShape();

    for (int i = 0; i < BlockSize; ++i)
        for (int j = 0; j < BlockSize; ++j) {
            if (shape[i][j] == ' ')
                continue;

            const int row = y + i;
            const int col = x + j;

            if (row >= 0 && row < H && col >= 0 && col < W)
                screen[row][col] = shape[i][j];
        }

    Frame frame;
    frame.text.reserve(H * (W * 2 + PanelGap + PanelWidth + 1));

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j)
            frame.appendCell(screen[i][j]);

        frame.append(std::string(PanelGap, ' '));
        appendPanelLine(frame, i, stats, next);
        frame.append("\n");
    }

    print(frame);
}

void Renderer::drawStartScreen(const HighScores& scores) const {
    clearScreen();

    std::cout << "TETRIS - Nhom 05\n\n";
    printHighScores(scores);
    std::cout << "\nPress any key to start..." << std::flush;
}

void Renderer::drawGameOver(int score, bool newHighScore) const {
    clearScreen();

    std::cout << "GAME OVER\n\n"
              << "SCORE : " << score << "\n\n";

    if (newHighScore)
        std::cout << "New high score! Enter your name: " << std::flush;
}

void Renderer::drawResults(const HighScores& scores, bool saved) const {
    std::cout << '\n';

    if (!saved)
        std::cout << "Could not save to highscore.txt, this score will be lost after exit.\n\n";

    printHighScores(scores);
    std::cout << "\nPress any key to exit..." << std::flush;
}

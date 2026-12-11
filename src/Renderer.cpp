#include "Renderer.h"

#include "Block.h"
#include "Board.h"
#include "GameStats.h"
#include "HighScores.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <windows.h>

namespace {
    constexpr int PanelGap = 3;
    constexpr int PanelWidth = 20;

    // Bảng thông tin bên phải bàn chơi, mỗi dòng ứng với một hàng của board.
    std::string panelLine(int row, const GameStats& stats) {
        switch (row) {
            case 1:  return "SCORE : " + std::to_string(stats.getScore());
            case 2:  return "LEVEL : " + std::to_string(stats.getLevel());
            case 3:  return "LINES : " + std::to_string(stats.getTotalLines());
            case 5:  return "CONTROLS";
            case 6:  return "A / D : Move";
            case 7:  return "W     : Rotate";
            case 8:  return "X     : Drop faster";
            case 9:  return "Q     : Quit";
            default: return "";
        }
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
                    const GameStats& stats) const {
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

    std::string frame;
    frame.reserve(H * (W * 2 + PanelGap + PanelWidth + 1));

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            frame += screen[i][j];
            frame += screen[i][j];
        }

        // Pad đủ PanelWidth để ghi đè hết ký tự cũ của frame trước.
        std::string panel = panelLine(i, stats);
        panel.resize(PanelWidth, ' ');
        frame.append(PanelGap, ' ');
        frame += panel;

        frame += '\n';
    }

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(console, COORD{0, 0});

    std::cout << frame << std::flush;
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

void Renderer::drawResults(const HighScores& scores) const {
    std::cout << '\n';
    printHighScores(scores);
    std::cout << "\nPress any key to exit..." << std::flush;
}

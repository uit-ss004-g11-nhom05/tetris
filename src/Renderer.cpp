#include "Renderer.h"

#include "Block.h"
#include "Board.h"
#include "GameStats.h"

#include <iostream>
#include <string>
#include <windows.h>

namespace {
    constexpr int PanelGap = 3;
    constexpr int PanelWidth = 20;

    // Bảng thông tin bên phải bàn chơi, mỗi dòng ứng với một hàng của board.
    std::string panelLine(int row, const GameStats& stats, const Block& next) {
        constexpr int NextTitleRow = 11;

        if (row > NextTitleRow && row <= NextTitleRow + BlockSize) {
            const char* shapeRow = next.getShape()[row - NextTitleRow - 1];
            std::string line;

            for (int j = 0; j < BlockSize; ++j) {
                line += shapeRow[j];
                line += shapeRow[j];
            }

            return line;
        }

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

    std::string frame;
    frame.reserve(H * (W * 2 + PanelGap + PanelWidth + 1));

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            frame += screen[i][j];
            frame += screen[i][j];
        }

        // Pad đủ PanelWidth để ghi đè hết ký tự cũ của frame trước.
        std::string panel = panelLine(i, stats, next);
        panel.resize(PanelWidth, ' ');
        frame.append(PanelGap, ' ');
        frame += panel;

        frame += '\n';
    }

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(console, COORD{0, 0});

    std::cout << frame << std::flush;
}

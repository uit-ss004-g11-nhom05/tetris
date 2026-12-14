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
#include <conio.h>

namespace {
    constexpr int PanelGap = 3;
    constexpr int PanelWidth = 20;
    constexpr int NextTitleRow = 12;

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
            case 9:  return "Space: Hard Drop";
            case 10:  return "Q     : Quit";
            case 11: return "P    : Pause";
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

    void clearScreen() {
        std::system("cls");
    }

    void print(const Frame& frame) {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        // màn hình luôn được xoá trước ván (ván đầu: frame phủ kín vùng bàn chơi,
        // ván chơi lại: askRestart() đã cls) nên bàn chơi luôn bắt đầu từ dòng 0.
        constexpr SHORT top = 0;

        constexpr int RowWidth = W * 2 + PanelGap + PanelWidth;
        std::vector<CHAR_INFO> buffer;

        // dựng frame -> back buffer
        for (size_t i = 0; i < frame.text.size(); ++i) {
            if (frame.text[i] == '\n')
                continue;

            CHAR_INFO ch{};
            ch.Char.AsciiChar = frame.text[i];
            ch.Attributes = frame.colors[i];
            buffer.push_back(ch);
        }

        // vùng sẽ nhận bàn chơi: từ cột 0, dòng top, rộng RowWidth, cao H
        const SHORT bottom = static_cast<SHORT>(top + H - 1);
        SMALL_RECT region{0, top, RowWidth - 1, bottom};
        const COORD bufferSize{RowWidth, H};
        const COORD bufferStart{0, 0}; // lấy dữ liệu từ ô đầu tiên

        // back buffer -> console screen buffer
        WriteConsoleOutputA(console, buffer.data(), bufferSize, bufferStart, &region);

        SetConsoleCursorPosition(console, COORD{0, H});
    }

    void printHighScores(const HighScores& scores) {
        std::cout << "HIGH SCORES:\n";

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
                    const Block& next, const GameStats& stats, int ghostY) const {
    char screen[H][W];

    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            screen[i][j] = board.cellAt(i, j);

    const char (*shape)[BlockSize] = block.getShape();

    // Ghost piece
for (int i = 0; i < BlockSize; ++i) {
    for (int j = 0; j < BlockSize; ++j) {
        if (shape[i][j] == ' ') continue;
        const int row = ghostY + i;
        const int col = x + j;
        if (row >= 0 && row < H && col >= 0 && col < W && (screen[row][col] == '.' || screen[row][col] == ' ')) {
            screen[row][col] = ':';
        }
    }
}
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
    std::cout << "\nHOW TO PLAY:\n";
    std::cout << "  A - Move Left\n";
    std::cout << "  D - Move Right\n";
    std::cout << "  X - Drop Faster\n";
    std::cout << "  W - Rotate\n\n";
    std::cout << "  Fill a full row to clear it and score!\n";

    std::cout << "\n------------------------\n"
        << "  [P] Play   [Q] Quit\n"
        << "------------------------\n" << std::flush;
}

void Renderer::drawGameOver(int score, bool newHighScore) const {
    clearScreen();

    std::cout << "GAME OVER!\n\n"
              << "SCORE : " << score << "\n\n";

    if (newHighScore)
        std::cout << "New high score! Enter your name: " << std::flush;
}

void Renderer::drawResults(const HighScores& scores, bool saved) const {
    std::cout << '\n';

    if (!saved)
        std::cout << "Could not save to highscore.txt, this score will be lost after exit.\n\n";

    printHighScores(scores);
}

bool Renderer::askRestart() const {
std::cout << "\n------------------------\n"
          << "  [R] Replay   [Q] Quit\n"
          << "------------------------\n" << std::flush;

    while (true) {
        const int key = getch();

        if (key == 'r' || key == 'R') {
            clearScreen();
            return true;
        }
        if (key == 'q' || key == 'Q')
            return false;
    }
}

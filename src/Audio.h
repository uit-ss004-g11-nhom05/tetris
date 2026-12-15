#pragma once

// Audio cho game Tetris console - dung Beep() cua Windows
// Khong dung SFML, khong can cai them thu vien
class Audio {
public:
    static void playMove(); // khi di chuyen khoi
    static void playRotate(); // khi xoay khoi
    static void playClearLine(); // khi xoa duoc hang
    static void playGameOver(); // khi game over
    static void playStart(); // khi vao man hinh bat dau
};

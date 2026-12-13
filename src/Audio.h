#pragma once

// Audio cho game Tetris console - dung Beep() cua Windows
// Khong dung SFML, khong can cai them thu vien
class Audio {
public:
    static void playMove();      // khi bam A/D di chuyen
    static void playRotate();    // khi bam W xoay khoi
    static void playClearLine(); // khi an duoc 1 hang
    static void playGameOver();  // khi thua - khoi cham dinh
    static void playStart();     // khi vao man hinh bat dau
};

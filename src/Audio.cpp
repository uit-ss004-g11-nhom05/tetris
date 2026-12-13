#include "Audio.h"

#ifdef _WIN32
#include <windows.h>
#endif

void Audio::playMove() {
#ifdef _WIN32
    Beep(600, 30);
#endif
}

void Audio::playRotate() {
#ifdef _WIN32
    Beep(800, 30);
#endif
}

void Audio::playClearLine() {
#ifdef _WIN32
    Beep(1000, 80);
    Beep(1200, 80);
#endif
}

void Audio::playGameOver() {
#ifdef _WIN32
    Beep(400, 200);
    Beep(300, 200);
    Beep(200, 300);
#endif
}

void Audio::playStart() {
#ifdef _WIN32
    Beep(523, 100);
    Beep(659, 100);
    Beep(784, 150);
#endif
}

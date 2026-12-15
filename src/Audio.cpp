#include "Audio.h"

#include <atomic>
#include <utility>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    struct Note {
        int freq;
        int ms;
    };

    // âm giai điệu cho dễ nghe
    enum : int { A3 = 220, D4 = 294, F4 = 349, A4 = 440, C5 = 523, E5 = 659, G5 = 784, B5 = 988, C6 = 1047 };

#ifdef _WIN32
    std::atomic<int> active{0}; // số luồng âm thanh đang phát

    DWORD WINAPI worker(LPVOID param) {
        auto* notes = static_cast<std::vector<Note>*>(param);

        for (const Note& n : *notes) {
            if (n.freq > 0)
                Beep(n.freq, n.ms);
            else
                Sleep(n.ms);
        }

        delete notes;
        --active;
        return 0;
    }

    // important = false: bỏ qua nếu đang có âm khác phát (tránh dồn âm khi giữ phím)
    void play(std::vector<Note> notes, bool important) {
        if (!important && active > 0)
            return;

        ++active;
        auto* p = new std::vector<Note>(std::move(notes));
        HANDLE h = CreateThread(nullptr, 0, worker, p, 0, nullptr);

        if (h) {
            CloseHandle(h);
        } else {
            delete p;
            --active;
        }
    }
#else
    void play(std::vector<Note>, bool) {}
#endif
}

void Audio::playMove() {
    play({{E5, 20}}, false);
}

void Audio::playRotate() {
    play({{G5, 20}, {B5, 25}}, false);
}

void Audio::playClearLine() {
    play({{C5, 60}, {G5, 90}}, true);
}

void Audio::playGameOver() {
    play({{A4, 150}, {F4, 150}, {D4, 150}, {A3, 400}}, true);
}

void Audio::playStart() {
    play({{C5, 80}, {E5, 80}, {G5, 80}, {C6, 200}}, true);
}

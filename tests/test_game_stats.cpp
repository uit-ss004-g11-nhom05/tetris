#include "mini_test.h"
#include "GameStats.h"

void initial_state() {
    GameStats stats;

    CHECK(stats.getScore() == 0);
    CHECK(stats.getTotalLines() == 0);
    CHECK(stats.getLevel() == 1);
    CHECK(stats.getDropDelay() == 500);
}

void score_by_cleared_lines() {
    GameStats s1, s2, s3, s4;

    s1.addClearedLines(1);
    s2.addClearedLines(2);
    s3.addClearedLines(3);
    s4.addClearedLines(4);

    CHECK(s1.getScore() == 100);
    CHECK(s2.getScore() == 300);
    CHECK(s3.getScore() == 500);
    CHECK(s4.getScore() == 800);

    CHECK(s4.getTotalLines() == 4); // tổng dòng, không phải số điểm
}

// xóa dòng: 0 dòng hoặc âm
void ignores_non_positive_lines() {
    GameStats stats;

    stats.addClearedLines(0);
    stats.addClearedLines(-3);

    CHECK(stats.getScore() == 0);
    CHECK(stats.getTotalLines() == 0);
    CHECK(stats.getLevel() == 1);
}

// điểm (số dòng) tích lũy
void accumulates_score_and_lines() {
    GameStats stats;

    stats.addClearedLines(1);
    stats.addClearedLines(2);

    CHECK(stats.getScore() == 400);
    CHECK(stats.getTotalLines() == 3);
}

// lên level mỗi khi tích được 5 dòng
void levels_up_every_five_lines() {
    GameStats stats;

    stats.addClearedLines(4); // tổng 4 dòng
    CHECK(stats.getLevel() == 1); // biên dưới

    stats.addClearedLines(1); // tổng 5 dòng
    CHECK(stats.getLevel() == 2); // đúng biên

    stats.addClearedLines(4); // tổng 9 dòng
    CHECK(stats.getLevel() == 2);

    stats.addClearedLines(1); // tổng 10 dòng
    CHECK(stats.getLevel() == 3);

    GameStats other;
    other.addClearedLines(4);
    other.addClearedLines(1); // cộng dồn qua nhiều lần gọi
    CHECK(other.getLevel() == 2);
}

// tốc độ rơi tỉ lệ nghịch với level
void drop_delay_decreases_with_level() {
    GameStats stats;
    CHECK(stats.getDropDelay() == 500); // level 1

    stats.addClearedLines(4);
    stats.addClearedLines(1); // tổng 5 dòng
    CHECK(stats.getDropDelay() == 450); // level 2

    stats.addClearedLines(35); // tổng 40 dòng
    CHECK(stats.getDropDelay() == 100); // level 9: vừa chạm sàn

    stats.addClearedLines(5); // tổng 45 dòng
    CHECK(stats.getDropDelay() == 100); // level 10: thời gian rơi không thấp hơn 100
}

// reset
void reset_restores_initial_state() {
    GameStats stats;
    stats.addClearedLines(4);
    stats.addClearedLines(4);
    stats.addClearedLines(4); // tổng 12 dòng

    stats.reset();

    CHECK(stats.getScore() == 0);
    CHECK(stats.getTotalLines() == 0);
    CHECK(stats.getLevel() == 1);
    CHECK(stats.getDropDelay() == 500);
}

int main() {
    initial_state();
    score_by_cleared_lines();
    ignores_non_positive_lines();
    accumulates_score_and_lines();
    levels_up_every_five_lines();
    drop_delay_decreases_with_level();
    reset_restores_initial_state();

    if (failed == 0)
        std::cout << __FILE__ << ": ALL TESTS PASSED\n";

    return failed;
}

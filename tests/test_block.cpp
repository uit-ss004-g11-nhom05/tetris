#include "mini_test.h"
#include "Block.h"
#include "Board.h"

namespace {
    // L không đối xứng -> xoay mới khác
    const char lShape[4][4] = {
        {' ','L',' ',' '},
        {' ','L',' ',' '},
        {' ','L','L',' '},
        {' ',' ',' ',' '}
    };

    const char oShape[4][4] = {
        {' ',' ',' ',' '},
        {' ','O','O',' '},
        {' ','O','O',' '},
        {' ',' ',' ',' '}
    };
}

// quên gán lại shape sau khi rotate, hoặc xoay sai chiều.
void rotate_changes_shape() {
    Board board;
    Block block(lShape);

    block.rotate(board, 5, 5);

    // L xoay 90 độ (clockwise) -> hàng ngang 3 ô + 1 ô thò xuống dưới-trái
    CHECK(block.getShape()[1][1] == 'L');
    CHECK(block.getShape()[1][2] == 'L');
    CHECK(block.getShape()[1][3] == 'L');
    CHECK(block.getShape()[2][1] == 'L');

    // vị trí cũ không còn 'L' -> chứng minh shape đã được ghi đè
    CHECK(block.getShape()[0][1] == ' ');
    CHECK(block.getShape()[2][2] == ' ');
}

// vẫn xoay dù vị trí sau xoay đụng viền phải
void rotate_blocked_stays_unchanged() {
    Board board;
    Block block(lShape);

    block.rotate(board, 11, 5); // dạng xoay sẽ thò ra cột 14

    CHECK(block.getShape()[0][1] == 'L');
    CHECK(block.getShape()[1][1] == 'L');
    CHECK(block.getShape()[2][1] == 'L');
    CHECK(block.getShape()[2][2] == 'L');
}

// OBlock override rotate() thành no-op -> shape không đổi.
void o_block_ignores_rotate() {
    Board board;
    OBlock block(oShape);

    block.rotate(board, 5, 5);

    CHECK(block.getShape()[1][1] == 'O');
    CHECK(block.getShape()[1][2] == 'O');
    CHECK(block.getShape()[2][1] == 'O');
    CHECK(block.getShape()[2][2] == 'O');
}

int main() {
    rotate_changes_shape();
    rotate_blocked_stays_unchanged();
    o_block_ignores_rotate();

    if (failed == 0)
        std::cout << __FILE__ << ": ALL TESTS PASSED\n";

    return failed;
}

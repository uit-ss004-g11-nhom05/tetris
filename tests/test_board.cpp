#include "mini_test.h"
#include "Board.h"

namespace {
    const char oneCell[4][4] = {
        {'I',' ',' ',' '},
        {' ',' ',' ',' '},
        {' ',' ',' ',' '},
        {' ',' ',' ',' '}
    };

    const char bar4[4][4] = {
        {'I','I','I','I'},
        {' ',' ',' ',' '},
        {' ',' ',' ',' '},
        {' ',' ',' ',' '}
    };

    // lấp kín hàng bằng 3 thanh bar4 + 1 ô đơn (cột 1..13)
    void fillInnerRow(Board& board, int row) {
        board.placeBlock(Block(bar4), 1, row);
        board.placeBlock(Block(bar4), 5, row);
        board.placeBlock(Block(bar4), 9, row);
        board.placeBlock(Block(oneCell), 13, row);
    }
}

void placement_hits_walls() {
    Board board;

    CHECK(board.isValidPlacement(oneCell, 1, 1)); // sát viền vẫn hợp lệ
    CHECK(board.isValidPlacement(oneCell, 13, 18)); // góc dưới-phải vẫn hợp lệ

    CHECK_FALSE(board.isValidPlacement(oneCell, 0, 5)); // chạm viền trái
    CHECK_FALSE(board.isValidPlacement(oneCell, 14, 5)); // chạm viền phải
    CHECK_FALSE(board.isValidPlacement(oneCell, 5, 0)); // chạm viền trên
    CHECK_FALSE(board.isValidPlacement(oneCell, 5, 19)); // chạm viền dưới
}

// kiểm tra va chạm: không cho đặt khối lên ô đã bị chiếm
void placement_hits_existing_block() {
    Board board;
    board.placeBlock(Block(oneCell), 5, 5);

    CHECK_FALSE(board.isValidPlacement(oneCell, 5, 5));
    CHECK(board.isValidPlacement(oneCell, 6, 5));
}

// khi xoá nhiều hàng liền nhau, hàng phía trên phải trượt xuống đúng số hàng đã xoá
void remove_two_rows_shifts_above() {
    Board board;
    board.placeBlock(Block(oneCell), 1, 13); // marker tại (row=13, col=1)

    fillInnerRow(board, 15);
    fillInnerRow(board, 16);

    CHECK(board.removeLines() == 2);
    CHECK(board.cellAt(15, 1) == 'I'); // marker trượt xuống 2 hàng
    CHECK(board.cellAt(16, 1) == ' '); // hàng mới bên dưới phải trống
}

// reset bàn chơi, xóa các khối bên trong nhưng giữ nguyên tường
void reset_clears_interior_keeps_borders() {
    Board board;
    board.placeBlock(Block(oneCell), 5, 5);

    board.reset();

    CHECK(board.cellAt(5, 5) == ' ');

    // kiểm tra tường ở cạnh trên và dưới
    for (int col = 0; col < W; ++col) {
        CHECK(board.cellAt(0, col) == '#');
        CHECK(board.cellAt(H - 1, col) == '#');
    }

    // kiểm tra tường ở cạnh trái và phải
    for (int row = 0; row < H; ++row) {
        CHECK(board.cellAt(row, 0) == '#');
        CHECK(board.cellAt(row, W - 1) == '#');
    }
}

int main() {
    placement_hits_walls();
    placement_hits_existing_block();
    remove_two_rows_shifts_above();
    reset_clears_interior_keeps_borders();

    if (failed == 0)
        std::cout << __FILE__ << ": ALL TESTS PASSED\n";

    return failed;
}

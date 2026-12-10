#include "Block.h"
#include "Board.h"

Block::Block(const char initialShape[BlockSize][BlockSize]) {
    for (int i = 0; i < BlockSize; ++i)
        for (int j = 0; j < BlockSize; ++j)
            shape[i][j] = initialShape[i][j];
}

// Xoay khối 90 độ theo chiều kim đồng hồ nếu vị trí sau khi xoay hợp lệ.
void Block::rotate(const Board& board, int x, int y) {
    char rotated[BlockSize][BlockSize]{};

    for (int i = 0; i < BlockSize; ++i)
        for (int j = 0; j < BlockSize; ++j)
            rotated[i][j] = shape[BlockSize - 1 - j][i];

    if (board.isValidPlacement(rotated, x, y)) {
        for (int i = 0; i < BlockSize; ++i)
            for (int j = 0; j < BlockSize; ++j)
                shape[i][j] = rotated[i][j];
    }
}

const char (*Block::getShape() const)[BlockSize] {
    return shape;
}

void OBlock::rotate(const Board&, int, int) {
    // Hình dạng khối không thay đổi trực quan sau khi xoay 90 độ.
}

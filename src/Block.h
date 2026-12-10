#pragma once

constexpr int BlockSize = 4;

class Board;

using Shape = char[BlockSize][BlockSize];

class Block {
protected:
    char shape[BlockSize][BlockSize]{};

public:

    explicit Block(const char initialShape[BlockSize][BlockSize]);
    virtual ~Block() = default;

    virtual void rotate(const Board& board, int x, int y);

    const char (*getShape() const)[BlockSize];
};

class OBlock : public Block {
public:
    using Block::Block;

    void rotate(const Board& board, int x, int y) override;
};

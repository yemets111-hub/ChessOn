#pragma once

class Board;

class Piece
{
protected:
    bool white;
    char symbol;

    bool hasMoved;

public:
    Piece(bool white, char symbol);
    virtual ~Piece() = default;
    bool isWhite() const;
    char getSymbol() const;
    bool getHasMoved() const;
    void setHasMoved(bool moved);
    virtual bool isValidMove(
        int startX,
        int startY,
        int endX,
        int endY,
        Board& board
    ) = 0;
};

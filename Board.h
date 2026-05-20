#pragma once

#include "Piece.h"
#include "MoveData.h"


class Board
{
private:
    Piece* board[8][8];

public:
    Board();

    ~Board();

    Piece* getPiece(int x, int y) const;

    void setPiece(int x, int y, Piece* piece);

    bool movePiece(
        int startX,
        int startY,
        int endX,
        int endY
    );

    bool isInsideBoard(int x, int y) const;

    void print() const;

    MoveData makeTemporaryMove(
        int startX,
        int startY,
        int endX,
        int endY
    );

    void undoMove(
        MoveData moveData
    );
    MoveData lastMove;
    MoveData getLastMove() const;
    bool isPathClear(int x1, int y, int x2);
    bool isSquareSafe(int x, int y, bool white);
};
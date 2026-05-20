#pragma once
#include "Piece.h"

class Bishop : public Piece
{
public:
    Bishop(bool white);

    bool isValidMove(
        int startX,
        int startY,
        int endX,
        int endY,
        Board& board
    ) override;
};


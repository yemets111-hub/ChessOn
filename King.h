#pragma once
#include "Piece.h"

class King : public Piece
{
public:
    King(bool white);

    bool isValidMove(
        int startX,
        int startY,
        int endX,
        int endY,
        Board& board
    ) override;
};


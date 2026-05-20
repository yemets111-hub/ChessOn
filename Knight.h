#pragma once
#include "Piece.h"

class Knight : public Piece
{
public:
    Knight(bool white);

    bool isValidMove(
        int startX,
        int startY,
        int endX,
        int endY,
        Board& board
    ) override;
};


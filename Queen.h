#pragma once
#include "Piece.h"

class Queen : public Piece
{
public:
    Queen(bool white);

    bool isValidMove(
        int startX,
        int startY,
        int endX,
        int endY,
        Board& board
    ) override;
};


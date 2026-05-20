#pragma once
#include "Piece.h"

class Pawn : public Piece
{
public:
    Pawn(bool white);

    bool isValidMove(
        int startX,
        int startY,
        int endX,
        int endY,
        Board& board
    ) override;
};


// Rook.cpp
#include "Rook.h"
#include "Board.h"
#include "MoveValidator.h"

Rook::Rook(bool white)
    : Piece(white, white ? 'R' : 'r')
{
}

bool Rook::isValidMove(
    int startX,
    int startY,
    int endX,
    int endY,
    Board& board)
{
    bool straight =
        startX == endX ||
        startY == endY;

    if (!straight)
    {
        return false;
    }

    return MoveValidator::isPathClear(
        startX,
        startY,
        endX,
        endY,
        board
    );
}

// Queen.cpp
#include "Queen.h"
#include <cmath>
#include "MoveValidator.h"

Queen::Queen(bool white)
    : Piece(white, white ? 'Q' : 'q')
{
}

bool Queen::isValidMove(
    int startX,
    int startY,
    int endX,
    int endY,
    Board& board)
{
    int dx = abs(endX - startX);
    int dy = abs(endY - startY);

    bool straight =
        startX == endX ||
        startY == endY;

    bool diagonal =
        dx == dy;

    if (!straight && !diagonal)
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

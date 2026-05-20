// Knight.cpp
#include "Knight.h"
#include <cmath>

Knight::Knight(bool white)
    : Piece(white, white ? 'N' : 'n')
{
}

bool Knight::isValidMove(
    int startX,
    int startY,
    int endX,
    int endY,
    Board& board)
{
    int dx = abs(endX - startX);
    int dy = abs(endY - startY);

    return (dx == 2 && dy == 1) ||
        (dx == 1 && dy == 2);
}

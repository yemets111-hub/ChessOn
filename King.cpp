// King.cpp
#include "King.h"
#include <cmath>
#include "CheckManager.h"

King::King(bool white)
    : Piece(white, white ? 'K' : 'k')
{
}

bool King::isValidMove(
    int startX,
    int startY,
    int endX,
    int endY,
    Board& board)
{
    int dx = endX - startX;
    int dy = endY - startY;

    if (abs(dx) <= 1 && abs(dy) <= 1)
        return true;

    if (!getHasMoved() &&
        dy == 0 &&
        abs(dx) == 2)
    {
        return true;
    }

    return false;
}
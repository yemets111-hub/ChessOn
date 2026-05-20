#include "MoveValidator.h"
#include "Board.h"

bool MoveValidator::isPathClear(
    int startX,
    int startY,
    int endX,
    int endY,
    Board& board)
{
    int dx = 0;
    int dy = 0;

    if (endX > startX)
        dx = 1;
    else if (endX < startX)
        dx = -1;

    if (endY > startY)
        dy = 1;
    else if (endY < startY)
        dy = -1;

    int currentX = startX + dx;
    int currentY = startY + dy;

    while (currentX != endX ||
        currentY != endY)
    {
        if (board.getPiece(
            currentX,
            currentY) != nullptr)
        {
            return false;
        }

        currentX += dx;
        currentY += dy;
    }

    return true;
}
#include "Bishop.h"
#include <cmath>
#include "MoveValidator.h"

Bishop::Bishop(bool white)
    : Piece(white, white ? 'B' : 'b')
{
}

bool Bishop::isValidMove(
    int startX,
    int startY,
    int endX,
    int endY,
    Board& board)
{
    int dx = abs(endX - startX);
    int dy = abs(endY - startY);

    if (dx != dy)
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

#include "Pawn.h"
#include "Board.h"
#include <cmath>

Pawn::Pawn(bool white)
    : Piece(white, white ? 'P' : 'p')
{
}

bool Pawn::isValidMove(
    int startX,
    int startY,
    int endX,
    int endY,
    Board& board)
{
    int direction;

    if (white)
    {
        direction = -1;
    }
    else
    {
        direction = 1;
    }

    Piece* target =
        board.getPiece(endX, endY);

    if (startX == endX &&
        endY == startY + direction)
    {
        if (target == nullptr)
        {
            return true;
        }
    }

    bool firstMove =
        !getHasMoved();
    if (firstMove &&
        startX == endX &&
        endY == startY + 2 * direction)
    {
        int middleY =
            startY + direction;
        if (board.getPiece(endX, middleY) == nullptr &&
            target == nullptr)
        {
            return true;
        }
    }

    int dx = endX - startX;
    if ((dx == 1 || dx == -1) &&
        endY == startY + direction)
    {

        if (target != nullptr)
        {
            if (target->isWhite() != white)
            {
                return true;
            }
        }

        if (target == nullptr)
        {
            MoveData lastMove =
                board.getLastMove();

            Piece* lastPiece =
                lastMove.movedPiece;

            Pawn* pawn =
                dynamic_cast<Pawn*>(lastPiece);

            if (pawn == nullptr)
            {
                return false;
            }

            if (pawn->isWhite() == white)
            {
                return false;
            }
            if (abs(lastMove.endY -
                lastMove.startY) != 2)
            {
                return false;
            }
            if (lastMove.endY != startY)
            {
                return false;
            }

            if (lastMove.endX != endX)
            {
                return false;
            }

            return true;
        }
    }

    return false;
}

#include "CheckManager.h"

#include "Board.h"
#include "Piece.h"
#include "King.h"

bool CheckManager::findKing(
    bool whiteKing,
    Board& board,
    int& kingX,
    int& kingY)
{
    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 8; x++)
        {
            Piece* piece =
                board.getPiece(x, y);

            if (piece == nullptr)
            {
                continue;
            }

            King* king =
                dynamic_cast<King*>(piece);

            if (king != nullptr &&
                piece->isWhite() == whiteKing)
            {
                kingX = x;
                kingY = y;

                return true;
            }
        }
    }

    return false;
}
bool CheckManager::isKingInCheck(
    bool whiteKing,
    Board& board)
{
    int kingX;
    int kingY;

    if (!findKing(
        whiteKing,
        board,
        kingX,
        kingY))
    {
        return false;
    }

    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 8; x++)
        {
            Piece* piece =
                board.getPiece(x, y);

            if (piece == nullptr)
            {
                continue;
            }

            if (piece->isWhite() == whiteKing)
            {
                continue;
            }

            if (piece->isValidMove(
                x,
                y,
                kingX,
                kingY,
                board))
            {
                return true;
            }
        }
    }

    return false;
}
bool CheckManager::hasAnyLegalMove(
    bool whitePlayer,
    Board& board)
{
    for (int startY = 0; startY < 8; startY++)
    {
        for (int startX = 0; startX < 8; startX++)
        {
            Piece* piece =
                board.getPiece(
                    startX,
                    startY
                );

            if (piece == nullptr)
            {
                continue;
            }

            if (piece->isWhite() != whitePlayer)
            {
                continue;
            }

            for (int endY = 0; endY < 8; endY++)
            {
                for (int endX = 0; endX < 8; endX++)
                {
                    if (!piece->isValidMove(
                        startX,
                        startY,
                        endX,
                        endY,
                        board))
                    {
                        continue;
                    }

                    MoveData moveData =
                        board.makeTemporaryMove(
                            startX,
                            startY,
                            endX,
                            endY
                        );

                    bool kingStillInCheck =
                        isKingInCheck(
                            whitePlayer,
                            board
                        );

                    board.undoMove(moveData);

                    if (!kingStillInCheck)
                    {
                        return true;
                    }
                }
            }
        }
    }

    return false;
}
bool CheckManager::isCheckmate(
    bool whiteKing,
    Board& board)
{
    return
        isKingInCheck(
            whiteKing,
            board
        )
        &&
        !hasAnyLegalMove(
            whiteKing,
            board
        );
}
bool CheckManager::isStalemate(
    bool whiteKing,
    Board& board)
{
    return
        !isKingInCheck(
            whiteKing,
            board
        )
        &&
        !hasAnyLegalMove(
            whiteKing,
            board
        );
}
bool CheckManager::isSquareUnderAttack(
    int x,
    int y,
    bool attackedByWhite,
    Board& board)
{
    for (int boardY = 0; boardY < 8; boardY++)
    {
        for (int boardX = 0; boardX < 8; boardX++)
        {
            Piece* piece =
                board.getPiece(
                    boardX,
                    boardY
                );

            if (piece == nullptr)
            {
                continue;
            }

            if (piece->isWhite() != attackedByWhite)
            {
                continue;
            }

            if (piece->isValidMove(
                boardX,
                boardY,
                x,
                y,
                board))
            {
                return true;
            }
        }
    }

    return false;
}
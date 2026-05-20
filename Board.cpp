#include <iostream>

#include "Piece.h"
#include "Board.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"

#include "CheckManager.h"
#include "MoveData.h"

Board::Board()
{
    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 8; x++)
        {
            board[y][x] = nullptr;
        }
    }

    // Black
    board[0][0] = new Rook(false);
    board[0][1] = new Knight(false);
    board[0][2] = new Bishop(false);
    board[0][3] = new Queen(false);
    board[0][4] = new King(false);
    board[0][5] = new Bishop(false);
    board[0][6] = new Knight(false);
    board[0][7] = new Rook(false);

    for (int x = 0; x < 8; x++)
    {
        board[1][x] = new Pawn(false);
    }

    // White
    board[7][0] = new Rook(true);
    board[7][1] = new Knight(true);
    board[7][2] = new Bishop(true);
    board[7][3] = new Queen(true);
    board[7][4] = new King(true);
    board[7][5] = new Bishop(true);
    board[7][6] = new Knight(true);
    board[7][7] = new Rook(true);

    for (int x = 0; x < 8; x++)
    {
        board[6][x] = new Pawn(true);
    }
}

Board::~Board()
{
    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 8; x++)
        {
            delete board[y][x];
        }
    }
}

Piece* Board::getPiece(int x, int y) const
{
    return board[y][x];
}

void Board::setPiece(int x, int y, Piece* piece)
{
    board[y][x] = piece;
}

bool Board::isInsideBoard(int x, int y) const
{
    return x >= 0 &&
        x < 8 &&
        y >= 0 &&
        y < 8;
}

bool Board::movePiece(
    int startX,
    int startY,
    int endX,
    int endY)
{
    if (!isInsideBoard(startX, startY) ||
        !isInsideBoard(endX, endY))
    {
        return false;
    }

    Piece* piece =
        board[startY][startX];

    if (piece == nullptr)
    {
        return false;
    }

    if (!piece->isValidMove(
        startX,
        startY,
        endX,
        endY,
        *this))
    {
        return false;
    }

    bool isKing =
        dynamic_cast<King*>(piece) != nullptr;

    int dx = endX - startX;
    bool castlingAttempt =
        isKing && abs(dx) == 2;
    Piece* target =
        board[endY][endX];

    if (target != nullptr)
    {
        if (target->isWhite() ==
            piece->isWhite())
        {
            return false;
        }
    }
    if (isKing && !piece->getHasMoved())
    {
        int row = startY;
        if (endX == startX + 2)
        {
            Rook* rook =
                dynamic_cast<Rook*>(board[row][7]);

            if (rook == nullptr)
            {
                return false;
            }

            std::cout
                << "rook moved = "
                << rook->getHasMoved()
                << std::endl;

            if (rook && !rook->getHasMoved())
            {
                if (isPathClear(startX, row, 7) &&
                    !CheckManager::isKingInCheck(piece->isWhite(), *this))
                {
                    if (!CheckManager::isKingInCheck(piece->isWhite(), *this))
                    {
                        MoveData moveData =
                            makeTemporaryMove(
                                startX,
                                startY,
                                5,
                                row
                            );

                        bool inCheck =
                            CheckManager::isKingInCheck(
                                piece->isWhite(),
                                *this
                            );

                        undoMove(moveData);

                        if (inCheck)
                        {
                            return false;
                        }

                        board[row][6] = piece;
                        board[row][4] = nullptr;

                        board[row][5] = rook;
                        board[row][7] = nullptr;

                        piece->setHasMoved(true);
                        rook->setHasMoved(true);

                        return true;
                    }
                }
            }
        }
        if (castlingAttempt)
        {
            return false;
        }

        if (endX == startX - 2)
        {
            Rook* rook =
                dynamic_cast<Rook*>(board[row][0]);

            if (rook == nullptr)
            {
                return false;
            }

            if (rook && !rook->getHasMoved())
            {
                if (isPathClear(startX, row, 0))
                {
                    MoveData moveData =
                        makeTemporaryMove(
                            startX,
                            startY,
                            3,
                            row
                        );

                    bool inCheck =
                        CheckManager::isKingInCheck(
                            piece->isWhite(),
                            *this
                        );

                    undoMove(moveData);

                    if (inCheck)
                    {
                        return false;
                    }
                    board[row][2] = piece;
                    board[row][4] = nullptr;

                    board[row][3] = rook;
                    board[row][0] = nullptr;

                    piece->setHasMoved(true);
                    rook->setHasMoved(true);

                    return true;
                }
            }
        }
        if (castlingAttempt)
        {
            return false;
        }
    }


    MoveData moveData =
        makeTemporaryMove(
            startX,
            startY,
            endX,
            endY
        );


    Pawn* pawn =
        dynamic_cast<Pawn*>(piece);

    if (pawn != nullptr)
    {
        if (startX != endX &&
            target == nullptr)
        {
            moveData.wasEnPassant = true;

            moveData.enPassantPawnX = endX;
            moveData.enPassantPawnY = startY;

            moveData.enPassantCapturedPawn =
                board[startY][endX];

            board[startY][endX] = nullptr;
        }
    }


    bool kingInCheck =
        CheckManager::isKingInCheck(
            piece->isWhite(),
            *this
        );

    if (kingInCheck)
    {
        undoMove(moveData);

        return false;
    }

    Piece* captured =
        moveData.capturedPiece;

    if (moveData.wasEnPassant)
    {
        captured =
            moveData.enPassantCapturedPawn;
    }

    piece->setHasMoved(true);

    Pawn* promotionPawn =
        dynamic_cast<Pawn*>(piece);

    if (promotionPawn != nullptr)
    {
        if (piece->isWhite() &&
            endY == 0)
        {
            moveData.wasPromotion = true;

            moveData.originalPawn =
                board[endY][endX];

            board[endY][endX] =
                new Queen(true);

            moveData.promotedPiece =
                board[endY][endX];
        }

        else if (!piece->isWhite() &&
            endY == 7)
        {
            moveData.wasPromotion = true;

            moveData.originalPawn =
                board[endY][endX];

            board[endY][endX] =
                new Queen(false);

            moveData.promotedPiece =
                board[endY][endX];
        }
    }

    if (captured != nullptr)
    {
        delete captured;
    }

    return true;
}
bool Board::isPathClear(int x1, int y, int x2)
{
    int step = (x2 > x1) ? 1 : -1;

    for (int x = x1 + step; x != x2; x += step)
    {
        if (board[y][x] != nullptr)
            return false;
    }

    return true;
}
bool Board::isSquareSafe(int x, int y, bool white)
{
    Piece* temp = board[y][x];

    board[y][x] = new King(white); 

    bool inCheck = CheckManager::isKingInCheck(white, *this);

    delete board[y][x];
    board[y][x] = temp;

    return !inCheck;
}

MoveData Board::getLastMove() const
{
    return lastMove;
}

void Board::print() const
{
    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 8; x++)
        {
            if (board[y][x] == nullptr)
            {
                std::cout << ". ";
            }
            else
            {
                std::cout
                    << board[y][x]->getSymbol()
                    << " ";
            }
        }

        std::cout << std::endl;
    }
}

MoveData Board::makeTemporaryMove(
    int startX,
    int startY,
    int endX,
    int endY)
{
    MoveData data;

    data.startX = startX;
    data.startY = startY;

    data.endX = endX;
    data.endY = endY;

    data.movedPiece =
        board[startY][startX];

    data.capturedPiece =
        board[endY][endX];

    data.movedPieceHadMoved =
        data.movedPiece->getHasMoved();

    data.movedPiece->setHasMoved(true);

    board[endY][endX] =
        board[startY][startX];

    board[startY][startX] = nullptr;

    lastMove = data;

    return data;
}

void Board::undoMove(
    MoveData moveData)
{

    board[moveData.startY]
        [moveData.startX] =
        moveData.movedPiece;

    board[moveData.endY]
        [moveData.endX] =
        moveData.capturedPiece;

    moveData.movedPiece->setHasMoved(
        moveData.movedPieceHadMoved
    );

    if (moveData.wasCastling)
    {
        board[moveData.rookStartY]
            [moveData.rookStartX] =
            moveData.rookPiece;

        board[moveData.rookEndY]
            [moveData.rookEndX] =
            nullptr;

        moveData.rookPiece->setHasMoved(
            moveData.rookHadMoved
        );
    }

    if (moveData.wasEnPassant)
    {
        board[moveData.enPassantPawnY]
            [moveData.enPassantPawnX] =
            moveData.enPassantCapturedPawn;
    }
}
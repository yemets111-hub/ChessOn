#pragma once

class Board;

class CheckManager
{
public:
    static bool isKingInCheck(
        bool whiteKing,
        Board& board
    );

    static bool isCheckmate(
        bool whiteKing,
        Board& board
    );

    static bool isStalemate(
        bool whiteKing,
        Board& board
    );
    static bool isSquareUnderAttack(
        int x,
        int y,
        bool attackedByWhite,
        Board& board
    );

private:
    static bool findKing(
        bool whiteKing,
        Board& board,
        int& kingX,
        int& kingY
    );
    static bool hasAnyLegalMove(
        bool whitePlayer,
        Board& board
    );
};


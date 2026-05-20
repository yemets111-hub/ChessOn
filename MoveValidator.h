#pragma once

class Board;

class MoveValidator
{
public:
    static bool isPathClear(
        int startX,
        int startY,
        int endX,
        int endY,
        Board& board
    );
};


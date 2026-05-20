#pragma once

#include "Piece.h"

struct MoveData
{
    int startX;
    int startY;

    int endX;
    int endY;

    Piece* movedPiece = nullptr;

    Piece* capturedPiece = nullptr;

    bool movedPieceHadMoved = false;

    bool wasCastling = false;
    Piece* rookPiece = nullptr;
    int rookStartX = 0;
    int rookStartY = 0;
    int rookEndX = 0;
    int rookEndY = 0;
    bool rookHadMoved = false;

    bool wasEnPassant = false;
    int enPassantPawnX;
    int enPassantPawnY;
    Piece* enPassantCapturedPawn = nullptr;

    bool wasPromotion = false;
    Piece* originalPawn = nullptr;
    Piece* promotedPiece = nullptr;
};


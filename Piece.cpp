// Piece.cpp
#include "Piece.h"

bool Piece::isWhite() const
{
    return white;
}

char Piece::getSymbol() const
{
    return symbol;
}
Piece::Piece(bool white, char symbol)
{
    this->white = white;
    this->symbol = symbol;

    hasMoved = false;
}
bool Piece::getHasMoved() const
{
    return hasMoved;
}

void Piece::setHasMoved(bool moved)
{
    hasMoved = moved;
}
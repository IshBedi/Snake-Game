#include "objPos.h"

// Small helper implementation for a position+symbol object.
// This file implements construction, copying, and moving 

// Default constructor
objPos::objPos()
{
    pos = new Pos;
    pos->x = 0;
    pos->y = 0;
    symbol = 0;
}


// Normal constructor
objPos::objPos(int xPos, int yPos, char sym)
{
    pos = new Pos;
    pos->x = xPos;
    pos->y = yPos;
    symbol = sym;
}


// Copy constructor (deep copy)
objPos::objPos(const objPos& other)
{
    pos = new Pos;
    pos->x = other.pos->x;
    pos->y = other.pos->y;
    symbol = other.symbol;
}


// Copy assignment (deep copy)
objPos& objPos::operator=(const objPos& other)
{
    if (this != &other)
    {
        pos->x = other.pos->x;
        pos->y = other.pos->y;
        symbol = other.symbol;
    }
    return *this;
}


// Move constructor
objPos::objPos(objPos&& other) noexcept
{
    pos = other.pos;
    symbol = other.symbol;


    other.pos = nullptr;
    other.symbol = 0;
}


// Move assignment
objPos& objPos::operator=(objPos&& other) noexcept
{
    if (this != &other)
    {
        delete pos;


        pos = other.pos;
        symbol = other.symbol;


        other.pos = nullptr;
        other.symbol = 0;
    }
    return *this;
}


// Destructor
objPos::~objPos()
{
    delete pos;
    pos = nullptr;
}


// Setters
void objPos::setObjPos(objPos o)
{
    pos->x = o.pos->x;
    pos->y = o.pos->y;
    symbol = o.symbol;
}


void objPos::setObjPos(int xPos, int yPos, char sym)
{
    pos->x = xPos;
    pos->y = yPos;
    symbol = sym;
}



// Getter returning a copy
objPos objPos::getObjPos() const
{
    objPos copy(pos->x, pos->y, symbol);
    return copy;
}


char objPos::getSymbol() const
{
    return symbol;
}


// Position compare
bool objPos::isPosEqual(const objPos* refPos) const
{
    return (refPos->pos->x == pos->x && refPos->pos->y == pos->y);
}


char objPos::getSymbolIfPosEqual(const objPos* refPos) const
{
    if (isPosEqual(refPos))
        return symbol;
    return 0;
}

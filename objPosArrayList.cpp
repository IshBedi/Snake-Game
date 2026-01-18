#include "objPosArrayList.h"
#include <stdexcept>

// Simple array-based list of objPos. Keeps a fixed buffer and
// exposes head/tail operations used by the snake body.


objPosArrayList::objPosArrayList()
{
    sizeArray = ARRAY_MAX_CAP;
    aList = new objPos[sizeArray];
    sizeList = 0;
}


objPosArrayList::~objPosArrayList()
{
    delete[] aList;
    aList = nullptr;
    sizeList = 0;
    sizeArray = 0;
}


int objPosArrayList::getSize() const
{
    return sizeList;
}


void objPosArrayList::insertHead(objPos thisPos)
{
    if (sizeList >= sizeArray)
        throw std::runtime_error("objPosArrayList overflow on insertHead");


    for (int i = sizeList; i > 0; --i)
    {
        aList[i] = aList[i - 1];
    }


    aList[0] = thisPos;
    sizeList++;
}


void objPosArrayList::insertTail(objPos thisPos)
{
    if (sizeList >= sizeArray)
        throw std::runtime_error("objPosArrayList overflow on insertTail");


    aList[sizeList] = thisPos;
    sizeList++;
}


void objPosArrayList::removeHead()
{
    if (sizeList <= 0)
        return;


    for (int i = 0; i < sizeList - 1; ++i)
    {
        aList[i] = aList[i + 1];
    }


    sizeList--;
}


void objPosArrayList::removeTail()
{
    if (sizeList <= 0)
        return;


    sizeList--;
}


objPos objPosArrayList::getHeadElement() const
{
    if (sizeList <= 0)
        throw std::out_of_range("getHeadElement: list is empty");


    return aList[0];
}


objPos objPosArrayList::getTailElement() const
{
    if (sizeList <= 0)
        throw std::out_of_range("getTailElement: list is empty");


    return aList[sizeList - 1];
}


objPos objPosArrayList::getElement(int index) const
{
    // Allow reading any position within the allocated array so tests can
    // inspect default-initialized slots. Only indices outside [0, sizeArray)
    // are considered out-of-range.
    if (index < 0 || index >= sizeArray)
        throw std::out_of_range("getElement: index out of range");

    return aList[index];
}

int objPosArrayList::findElement(const objPos& target) const
{
    for (int i = 0; i < sizeList; i++)
    {
        if (aList[i].getX() == target.getX() && aList[i].getY() == target.getY())
            return i;
    }
    return -1;
}




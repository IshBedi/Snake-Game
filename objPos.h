#ifndef OBJPOS_H
#define OBJPOS_H


// Pos struct to hold x y coordinates
typedef struct
{
    int x;
    int y;
} Pos;


class objPos
{
    private:
        Pos* pos;        
        char symbol;


    public:
        // Constructors
        objPos();
        objPos(int xPos, int yPos, char sym);


        // Rule of Minimum Four
        objPos(const objPos& other);               // copy constructor
        objPos& operator=(const objPos& other);    // copy assignment
        ~objPos();                                 // destructor


        // Optional but allowed
        objPos(objPos&& other) noexcept;           // move constructor
        objPos& operator=(objPos&& other) noexcept; // move assignment
       
        // Setters
        void setObjPos(objPos o);        
        void setObjPos(int xPos, int yPos, char sym);


        // Getters
        objPos getObjPos() const;
        char getSymbol() const;


        // Position comparison helpers
        bool isPosEqual(const objPos* refPos) const;
        char getSymbolIfPosEqual(const objPos* refPos) const;


        // Convenience accessors for x and y
        int getX() const { return pos->x; }
        int getY() const { return pos->y; }
};


#endif




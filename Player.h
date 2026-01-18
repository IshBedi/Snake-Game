#ifndef PLAYER_H
#define PLAYER_H

#include "objPos.h"
#include "objPosArrayList.h"

class GameMechs;

class Player
{
public:
    // Enum for player movement directions
    enum Dir {UP, DOWN, LEFT, RIGHT, STOP};

    Player(GameMechs* thisGMRef);
    ~Player();
    
    // Prevent copying: playerBody list shouldn't be duplicated
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    // Get current player head position
    void getPlayerPos(objPos& returnPos) const;
    
    // Update direction based on current input
    void updatePlayerDir();
    
    // Peek at where head will move next (without moving)
    objPos peekNextHeadPos() const;
    
    // Move player head to new position
    void movePlayerWithPos(const objPos& newHeadPos);
    
    // Check if player body occupies a specific cell
    bool isOccupying(int x, int y) const;
    
    // Check if player collided with own body
    bool isSelfCollision() const;
    
    // Grow snake by n segments
    void growBy(int n);
    
    // Get reference to player body list
    objPosArrayList* getPlayerBodyList();

private:
    objPosArrayList playerBody;  // Stack-allocated list
    Dir myDir;                   // Current movement direction
    GameMechs* mainGameMechsRef; // Not owned: don't delete
    
    // Check if two directions are opposite (invalid turn)
    bool isOppositeDirection(Dir current, Dir next) const;
    
    // Move player one cell (internal use)
    void movePlayer(bool grow);
};

#endif
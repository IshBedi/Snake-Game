#include "Player.h"
#include "GameMechs.h"

// playerBody allocated on stack: auto-cleanup
Player::Player(GameMechs* thisGMRef)
{
    // Store reference to game mechanics for input/state access
    mainGameMechsRef = thisGMRef;
    
    // Initialize direction to stopped
    myDir = STOP;
    
    // Calculate starting position (center of board)
    int startX = thisGMRef->getBoardSizeX() / 2;
    int startY = thisGMRef->getBoardSizeY() / 2;
    
    // Create initial snake head
    objPos startPos(startX, startY, '@');
    
    // Insert head into body list
    playerBody.insertHead(startPos);
}

// playerBody auto-cleanup via stack deallocation
Player::~Player()
{
}

// Return player head position via reference parameter
void Player::getPlayerPos(objPos& returnPos) const
{
    returnPos = playerBody.getHeadElement();
}

// Check if current and next direction are opposite (180-degree turn)
// This prevents instant self-collision (e.g., can't turn right while moving left)
bool Player::isOppositeDirection(Dir current, Dir next) const
{
    // Prevent UP->DOWN turn
    if (current == UP && next == DOWN) return true;
    // Prevent DOWN->UP turn
    if (current == DOWN && next == UP) return true;
    // Prevent LEFT->RIGHT turn
    if (current == LEFT && next == RIGHT) return true;
    // Prevent RIGHT->LEFT turn
    if (current == RIGHT && next == LEFT) return true;
    return false;
}

// Update player direction based on input
void Player::updatePlayerDir()
{
    // Get current input from GameMechs
    char input = mainGameMechsRef->getInput();
    
    // Keep current direction as default
    Dir requestedDir = myDir;
    
    // Update requested direction based on input
    if (input == 'w' || input == 'W') requestedDir = UP;
    else if (input == 's' || input == 'S') requestedDir = DOWN;
    else if (input == 'a' || input == 'A') requestedDir = LEFT;
    else if (input == 'd' || input == 'D') requestedDir = RIGHT;
    else if (input == 'q' || input == 'Q') mainGameMechsRef->setExitTrue();
    
    // Only allow direction change if not opposite direction (OOD restriction)
    if (!isOppositeDirection(myDir, requestedDir))
    {
        myDir = requestedDir;
    }
    
    // Clear input after processing
    mainGameMechsRef->clearInput();
}

// Calculate next position without actually moving
objPos Player::peekNextHeadPos() const
{
    // Get current head position
    objPos headPos = playerBody.getHeadElement();
    objPos nextPos = headPos;
    
    // Calculate new position based on current direction
    if (myDir == UP) nextPos.setObjPos(headPos.getX(), headPos.getY() - 1, '@');
    else if (myDir == DOWN) nextPos.setObjPos(headPos.getX(), headPos.getY() + 1, '@');
    else if (myDir == LEFT) nextPos.setObjPos(headPos.getX() - 1, headPos.getY(), '@');
    else if (myDir == RIGHT) nextPos.setObjPos(headPos.getX() + 1, headPos.getY(), '@');
    
    return nextPos;
}

// Internal movement: move one cell in current direction
void Player::movePlayer(bool grow)
{
    // Get next position based on direction
    objPos nextHead = peekNextHeadPos();
    
    // Add new head to front of body
    playerBody.insertHead(nextHead);
    
    // Remove tail if not growing (keep list same size)
    if (!grow)
        playerBody.removeTail();
}

// Move player to specific position (used for wrapping)
void Player::movePlayerWithPos(const objPos& newHeadPos)
{
    // Add new head at specified position
    playerBody.insertHead(newHeadPos);
    
    // Always remove tail (no growth in this function)
    playerBody.removeTail();
}

// Check if player body occupies a specific coordinate
bool Player::isOccupying(int x, int y) const
{
    // Check each segment of player body
    for (int i = 0; i < playerBody.getSize(); i++)
    {
        objPos segment = playerBody.getElement(i);
        if (segment.getX() == x && segment.getY() == y)
            return true;
    }
    return false;
}

// Check if player head collided with own body
bool Player::isSelfCollision() const
{
    // Get head position
    objPos headPos = playerBody.getHeadElement();
    
    // Check all body segments except head (start from index 1)
    for (int i = 1; i < playerBody.getSize(); i++)
    {
        objPos segment = playerBody.getElement(i);
        if (segment.getX() == headPos.getX() && segment.getY() == headPos.getY())
            return true;
    }
    return false;
}

// Get reference to body list (for external access)
objPosArrayList* Player::getPlayerBodyList()
{
    return &playerBody;
}

// Grow snake by n segments
void Player::growBy(int n)
{
    // Move n times with growth enabled (don't remove tail)
    for (int i = 0; i < n; i++)
    {
        movePlayer(true);  // true = grow
    }
}
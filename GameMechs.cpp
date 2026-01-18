#include "GameMechs.h"
#include "Player.h"
#include <cstdlib>
#include <ctime>

// Static: initialize random seed only once (saves CPU cycles)
static bool seed_initialized = false;

GameMechs::GameMechs()
{
    // Initialize board with default size
    boardSizeX = 20;
    boardSizeY = 10;

    // Initialize game state
    score = 0;
    exitFlag = false;
    loseFlag = false;
    winFlag = false;
    input = '\0';

    // Initialize food counters
    regularCount = 0;
    specialCount = 0;
    poisonCount = 0;

    // Initialize random seed only once for efficiency
    if (!seed_initialized)
    {
        srand(time(nullptr));
        seed_initialized = true;
    }

    // Generate initial food on board
    generateFood();
}

GameMechs::GameMechs(int boardX, int boardY)
{
    // Initialize board with custom dimensions
    boardSizeX = boardX;
    boardSizeY = boardY;

    // Initialize game state
    score = 0;
    exitFlag = false;
    loseFlag = false;
    winFlag = false;
    input = '\0';

    // Initialize food counters
    regularCount = 0;
    specialCount = 0;
    poisonCount = 0;

    // Initialize random seed only once for efficiency
    if (!seed_initialized)
    {
        srand(time(nullptr));
        seed_initialized = true;
    }

    // Generate initial food on board
    generateFood();
}

// No dynamic memory to cleanup
GameMechs::~GameMechs()
{
}

// Accessor for board width
int GameMechs::getBoardSizeX() const
{
    return boardSizeX;
}

// Accessor for board height
int GameMechs::getBoardSizeY() const
{
    return boardSizeY;
}

// Get current player score
int GameMechs::getScore() const
{
    return score;
}

// Add 1 point to score
void GameMechs::incrementScore()
{
    score++;
}

// Add variable points (can be negative for poison)
void GameMechs::addScore(int delta)
{
    score += delta;
    // Prevent score from going below 0
    if (score < 0)
        score = 0;
}

// Check if player requested exit
bool GameMechs::getExitFlagStatus() const
{
    return exitFlag;
}

// Set exit flag when player presses Q
void GameMechs::setExitTrue()
{
    exitFlag = true;
}

// Check if player lost (hit self)
bool GameMechs::getLoseFlagStatus() const
{
    return loseFlag;
}

// Set lose flag when player collides with body
void GameMechs::setLoseFlag()
{
    loseFlag = true;
}

// Check if player won (reached score goal)
bool GameMechs::getWinFlagStatus() const
{
    return winFlag;
}

// Set win flag when score reaches 30
void GameMechs::setWinFlag()
{
    winFlag = true;
}

// Get the last input character processed
char GameMechs::getInput() const
{
    return input;
}

// Store player input for next update
void GameMechs::setInput(char thisInput)
{
    input = thisInput;
}

// Clear input after processing
void GameMechs::clearInput()
{
    input = '\0';
}

// Generate random position on stack (efficient, no heap allocation)
// Avoids board borders by using range [1, boardSize-2]
objPos GameMechs::generateRandomPos()
{
    int randomX = rand() % (boardSizeX - 2) + 1; // X between 1 and boardSizeX-2
    int randomY = rand() % (boardSizeY - 2) + 1; // Y between 1 and boardSizeY-2

    return objPos(randomX, randomY, '*');
}

// Generate all three food types at random locations
void GameMechs::generateFood()
{
    // Generate regular food (*)
    regularFood = generateRandomPos();
    regularFood.setObjPos(regularFood.getX(), regularFood.getY(), '*');
    regularCount++; // Increment counter for UI display

    // Generate special food ($)
    specialFood = generateRandomPos();
    specialFood.setObjPos(specialFood.getX(), specialFood.getY(), '$');
    specialCount++;

    // Generate poison food (P)
    poisonFood = generateRandomPos();
    poisonFood.setObjPos(poisonFood.getX(), poisonFood.getY(), 'P');
    poisonCount++;
}

// Return the position of specified food type
objPos GameMechs::getFoodPos(char foodType) const
{
    if (foodType == '*')
        return regularFood;
    if (foodType == '$')
        return specialFood;
    if (foodType == 'P')
        return poisonFood;

    // Default to regular food if unknown type
    return regularFood;
}

// Get count of regular food eaten
int GameMechs::getRegularCount() const
{
    return regularCount;
}

// Get count of special food eaten
int GameMechs::getSpecialCount() const
{
    return specialCount;
}

// Get count of poison food eaten
int GameMechs::getPoisonCount() const
{
    return poisonCount;
}

// Check if player position overlaps with any food
char GameMechs::checkFoodCollision(const objPos &pos) const
{
    // Check collision with regular food
    if (pos.getX() == regularFood.getX() && pos.getY() == regularFood.getY())
        return '*';

    // Check collision with special food
    if (pos.getX() == specialFood.getX() && pos.getY() == specialFood.getY())
        return '$';

    // Check collision with poison food
    if (pos.getX() == poisonFood.getX() && pos.getY() == poisonFood.getY())
        return 'P';

    // No collision detected
    return '\0';
}

// Apply score and growth effects based on food type
void GameMechs::applyFoodEffect(char foodType, Player *player)
{
    // Regular food: +1 point, grow 1
    if (foodType == '*')
    {
        addScore(1);
        player->growBy(1);
    }
    // Special food: +3 points, grow 1
    else if (foodType == '$')
    {
        addScore(3);
        player->growBy(1);
    }
    // Poison food: -1 point, grow 3 (changed from grow 1)
    else if (foodType == 'P')
    {
        addScore(-1);
        player->growBy(3); // <--- changed line
    }
}

// Handle food collision: check, apply effects, and regenerate food
// Pass by reference: avoids copying objPos
void GameMechs::handleFoodCollision(const objPos &pos, Player *player)
{
    // Check if player collided with any food
    char foodType = checkFoodCollision(pos);

    // If collision occurred
    if (foodType != '\0')
    {
        // Apply food effect (score and growth)
        applyFoodEffect(foodType, player);

        // Regenerate all food at new random locations
        generateFood();
    }
}
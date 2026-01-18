#ifndef GAMEMECHS_H
#define GAMEMECHS_H

#include <cstdlib>
#include <ctime>
#include "objPos.h"
#include "objPosArrayList.h"

class Player;

class GameMechs
{
private:
    // Board dimensions
    int boardSizeX;
    int boardSizeY;
    
    // Game scoring and state
    int score;
    bool exitFlag;      // Player pressed Q to quit
    bool loseFlag;      // Player hit own body
    bool winFlag;       // Player reached goal score
    char input;         // Current input character from player
    
    // Stack-allocated food objects: no heap fragmentation
    objPos regularFood;      // Worth 1 point
    objPos specialFood;      // Worth 3 points
    objPos poisonFood;       // Worth -1 point
    
    // Track how many of each food type eaten
    int regularCount;
    int specialCount;
    int poisonCount;
    
    objPos generateRandomPos();
    void applyFoodEffect(char foodType, Player* player);

public:
    GameMechs();
    GameMechs(int boardX, int boardY);
    ~GameMechs();
    
    // Prevent copying: avoid duplicate memory allocations
    GameMechs(const GameMechs&) = delete;
    GameMechs& operator=(const GameMechs&) = delete;
    
    // Accessors for board dimensions
    int getBoardSizeX() const;
    int getBoardSizeY() const;
    
    // Score management
    int getScore() const;
    void incrementScore();
    void addScore(int delta);
    
    // Game state flags
    bool getExitFlagStatus() const;
    void setExitTrue();
    
    bool getLoseFlagStatus() const;
    void setLoseFlag();
    
    bool getWinFlagStatus() const;
    void setWinFlag();
    
    // Input handling
    char getInput() const;
    void setInput(char thisInput);
    void clearInput();
    
    // Food generation and management
    void generateFood();
    objPos getFoodPos(char foodType) const;
    int getRegularCount() const;
    int getSpecialCount() const;
    int getPoisonCount() const;
    
    // Core food collision logic
    void handleFoodCollision(const objPos& pos, Player* player);
    char checkFoodCollision(const objPos& pos) const;
};

#endif
#include "MacUILib.h"
#include "GameMechs.h"
#include "Player.h"
#include <memory>

#define DELAY_CONST 100000
// no actual game logic; OOD
class Game
{
private:
    // Smart pointers: auto-cleanup on destruction
    std::unique_ptr<GameMechs> gm;
    std::unique_ptr<Player> player;
    bool initialized;

    void Initialize()
    {
        // Prevent re-initialization if already started
        if (initialized)
            return;

        MacUILib_init();
        MacUILib_clearScreen();

        // Allocate GameMechs and Player on heap via smart pointers
        gm = std::unique_ptr<GameMechs>(new GameMechs(20, 10));
        player = std::unique_ptr<Player>(new Player(gm.get()));

        initialized = true;
    }

    void GetInput()
    {
        // Check if a character is available from user input
        if (MacUILib_hasChar())
            // Store the character in GameMechs for Player to process
            gm->setInput(MacUILib_getChar());
    }

    void RunLogic()
    {
        // Update player direction based on current input
        player->updatePlayerDir();

        // Get the next position where player head will move
        objPos nextHead = player->peekNextHeadPos();

        // Get board dimensions for boundary wrapping
        int bx = gm->getBoardSizeX();
        int by = gm->getBoardSizeY();

        // Wrap horizontally: if left edge, move to right; if right edge, move to left
        if (nextHead.getX() < 1)
            nextHead.setObjPos(bx - 2, nextHead.getY(), '@');
        else if (nextHead.getX() >= bx - 1)
            nextHead.setObjPos(1, nextHead.getY(), '@');

        // Wrap vertically: if top edge, move to bottom; if bottom edge, move to top
        if (nextHead.getY() < 1)
            nextHead.setObjPos(nextHead.getX(), by - 2, '@');
        else if (nextHead.getY() >= by - 1)
            nextHead.setObjPos(nextHead.getX(), 1, '@');

        // Move player to wrapped position
        player->movePlayerWithPos(nextHead);

        // Check if player collided with food and handle effects
        gm->handleFoodCollision(nextHead, player.get());

        // Check if player collided with itself (lose condition)
        if (player->isSelfCollision())
            gm->setLoseFlag();

        // Check if player reached score goal (win condition)
        if (gm->getScore() >= 30)
            gm->setWinFlag();
    }

    void DrawBoard()
    {
        // Get board dimensions
        int bx = gm->getBoardSizeX();
        int by = gm->getBoardSizeY();

        // Iterate through each cell on the board
        for (int y = 0; y < by; y++)
        {
            for (int x = 0; x < bx; x++)
            {
                // Draw border walls
                if (x == 0 || y == 0 || x == bx - 1 || y == by - 1)
                {
                    MacUILib_printf("#");
                }
                // Draw player body
                else if (player->isOccupying(x, y))
                {
                    MacUILib_printf("@");
                }
                // Draw regular food (*)
                else if (x == gm->getFoodPos('*').getX() && y == gm->getFoodPos('*').getY())
                {
                    MacUILib_printf("*");
                }
                // Draw special food ($)
                else if (x == gm->getFoodPos('$').getX() && y == gm->getFoodPos('$').getY())
                {
                    MacUILib_printf("$");
                }
                // Draw poison food (P)
                else if (x == gm->getFoodPos('P').getX() && y == gm->getFoodPos('P').getY())
                {
                    MacUILib_printf("P");
                }
                // Draw empty space
                else
                {
                    MacUILib_printf(" ");
                }
            }
            // New line after each row
            MacUILib_printf("\n");
        }
    }

    void DrawUI()
    {
        // Display game status and instructions
        MacUILib_printf("\n");
        MacUILib_printf("====================================\n");
        MacUILib_printf("Score: %d/30\n", gm->getScore());
        MacUILib_printf("====================================\n");
        MacUILib_printf("CONTROLS:\n");
        MacUILib_printf("  W - Move Up\n");
        MacUILib_printf("  S - Move Down\n");
        MacUILib_printf("  A - Move Left\n");
        MacUILib_printf("  D - Move Right\n");
        MacUILib_printf("  Q - Quit Game\n");
        MacUILib_printf("====================================\n");
        MacUILib_printf("FOOD VALUES:\n");
        MacUILib_printf("  * (Regular)  = +1 Point, Grow +1\n");
        MacUILib_printf("  $ (Special)  = +3 Points, Grow +1\n");
        MacUILib_printf("  P (Poison)   = -1 Point, Grow +3\n");
        MacUILib_printf("====================================\n");
        MacUILib_printf("GOAL: Reach 30 Points to Win!\n");
        MacUILib_printf("====================================\n");
    }

    void DrawScreen()
    {
        // Clear previous frame
        MacUILib_clearScreen();

        // Draw game board and UI info
        DrawBoard();
        DrawUI();
    }

    void LoopDelay()
    {
        // Add delay to control game speed
        MacUILib_Delay(DELAY_CONST);
    }

    void DisplayEndScreen()
    {
        // Clear screen for end message
        MacUILib_clearScreen();

        MacUILib_printf("\n\n");
        MacUILib_printf("====================================\n");

        // Display appropriate end message based on game outcome
        if (gm->getWinFlagStatus())
        {
            MacUILib_printf("        YOU WIN!\n");
            MacUILib_printf("    You reached 30 Points!\n");
        }
        else if (gm->getExitFlagStatus())
        {
            MacUILib_printf("    You quit the game.\n");
            MacUILib_printf("    Final Score: %d\n", gm->getScore());
        }
        else if (gm->getLoseFlagStatus())
        {
            MacUILib_printf("        GAME OVER\n");
            MacUILib_printf("   You hit your own body!\n");
            MacUILib_printf("    Final Score: %d\n", gm->getScore());
        }

        MacUILib_printf("====================================\n");
        MacUILib_printf("\n");
    }

public:
    Game() : gm(nullptr), player(nullptr), initialized(false) {}

    // Destructor auto-calls unique_ptr destructors (RAII pattern)
    ~Game() = default;

    void Run()
    {
        // Initialize game components
        Initialize();

        // Main game loop: continue until exit, lose, or win
        while (!gm->getExitFlagStatus() && !gm->getLoseFlagStatus() && !gm->getWinFlagStatus())
        {
            // Get user input each frame
            GetInput();

            // Update game logic (movement, collisions)
            RunLogic();

            // Render current game state
            DrawScreen();

            // Control frame rate
            LoopDelay();
        }

        // Show final game outcome
        DisplayEndScreen();
    }
};

int main()
{
    // Stack-allocated: auto-cleanup when main exits
    Game game;
    game.Run();
    return 0;
}

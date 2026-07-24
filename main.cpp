#include <iostream>
#include <ctime>
#include "Game.h"

/*
-------------------------------------------------------
 Function: main
 Objective:
   Entry point of the program. Initializes randomization,
   creates a Game object, and starts the game loop.

 Input:
   - None (no command-line arguments are used)

 Output:
   - int : Returns 0 to indicate successful program termination.
   - Program Behavior:
      1. Seeds the random number generator using the current time.
      2. Creates an instance of the Game class.
      3. Calls game.run() to start the main game logic.

-------------------------------------------------------
*/
int main()
{
    srand(time(NULL)); // Seed random number generator
    Game game;         // Create game object
    game.run();        // Start game execution
    return 0;          // Normal program termination
}

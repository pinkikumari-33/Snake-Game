#ifndef GAME_H
#define GAME_H

#include <iostream>  // Used for input output operations
#include <conio.h>   // Used for console I/O functions like getech(), kbhit()
#include <windows.h> // Provides windows API finctions (Sleep, system calls , colors , cursor control)
#include <ctime>     // Used for time related functions
#include <fstream>   // Used for file handling , here it is used to store Highest Score.

#include "Fruit.h" // Includes Fruit class
#include "Snake.h" // Includes Snake class
#include "Utlis.h" // Includes Utlis

class Game
{
private:
    /*
    ------------------------------------------------------------
    Defining a constant game boundary values so that they cannot be overwriten.

    width  :  Defines width of the play area.

    height :  Defines height of the play area.

    These values remain fixed for the entire game.
    ------------------------------------------------------------
    */
    const int width = 60;  // Defines width of console
    const int height = 25; // Defines height of console

    Snake snake; // Object of class snake to controll head, tail, and movement.
    Fruit fruit; // Fruit object storing position and respawn behaviour

    bool gameOver; // Becomes true when game ends.
    int score;     // Current Score of player.
    int gameType;  // Stores type of game player wants to play.
    int speed;     // Selects speed of snake's movement.

    int highScore; // Stores value of highest Score.

    // RAINBOW MODE : shifting snake tail color in rainbow format.
    bool rainbowMode;
    int rainbowIndex;         // To cycle between colors.
    void setColor(int color); // To select color for tail.

public:
    Game();               // Default Game constructor
    void hideCursor();    // Hides cursor for a clean game console.
    void loadHighScore(); // To load high score from HighScore.txt
    void saveHighScore(); // To save high score into 'HighScore.txt'

    void setup(); // To setup console
    void draw();  // Draws the snake game

    void input();   // Handles input
    void logic();   // Implements the actual logic of the snake movement.
    void endGame(); // Hnadles output screen once the game ends.

    void run(); // To run the game.
};

#endif
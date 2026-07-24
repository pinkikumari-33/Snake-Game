#include "Game.h" // Includes headder file 'Game.h'

void Game ::hideCursor()
{
    /*
    -------------------------------------------------------------
    Function: Game::hideCursor

    Objective:
        Hide the console text cursor to prevent the blinking caret
        from appearing during gameplay or animations.

    Input:
        None. Internally retrieves the standard output handle
        using GetStdHandle(STD_OUTPUT_HANDLE).

    Output:
        None
     -------------------------------------------------------------
    */

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;       // size doesn't matter much
    cursorInfo.bVisible = FALSE; // hide cursor

    SetConsoleCursorInfo(hOut, &cursorInfo);
}

Game ::Game() : snake(width / 2, height / 2), fruit(width, height)
{
    /*
    ------------------------------------------------------------
    Constructor : Game()
    Objective :
    Initializes the game with:
        • Snake placed at center of the screen.
        • First fruit generated inside the game area.
        • Score = 0
        • Tail length = 0
        • Speed = default 100ms
        • Direction of snake = STOP
        • Rainbow tail = OFF
        • Loads high score from file.

    Parameters :
    None (uses fixed width & height)

    Output :
    Prepared game environment ready for functions setup() and run().
    ------------------------------------------------------------
    */

    gameOver = false;        // Inital state of game.
    score = 0;               // Initial score value.
    snake.tailLength = 0;    // Initial tail length.
    speed = 100;             // Initial speed of game
    snake.dir = Snake::STOP; // Initial state of snake

    rainbowMode = false; // Rainbow tail = OFF
    rainbowIndex = 0;

    loadHighScore(); // Funtion to load high socre from file.
}

void Game ::setColor(int color)
{
    /*
    --------------------------------------------------------
    Helper function
    Objective : Sets Console Text Color

    GetStdHandle(STD_OUTPUT_HANDLE) gets access to the console screen
    so your program can change colors, move the cursor, or print text
    using Windows API.
    */
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void Game ::loadHighScore()
{
    /*
    ------------------------------------------------------------
    Objective :
    Reads the high score stored in "highscore.txt".
    If file is missing, sets highScore = 0.

    Parameters : None
    Output     : Loads highScore value.
    ------------------------------------------------------------
    */

    // Open the file "highscore.txt" to read the saved high score.
    std::ifstream file("highscore.txt");

    // If the file exists, read the high score from it else set highscore = 0.
    if (file.is_open())
        file >> highScore;
    else
        highScore = 0;
}

void Game ::saveHighScore()
{
    /*
    ------------------------------------------------------------
    Objective :
    Saves the current score into highscore.txt if it is
    greater than the previously saved high score.

    Parameters : None
    Output     : Updates highscore.txt when needed.
    ------------------------------------------------------------
    */

    // If current score is greater than high score then
    // opens file highscore.txt and writes value of score into it.
    if (score > highScore)
    {
        std::ofstream file("highscore.txt");
        file << score;
    }
}

void Game ::setup()
{
    /*
    Objective:
        Initialize the game by asking the user to choose the wall behavior
        (game type) and the speed level. Also displays a note about optional
        features such as the rainbow snake tail.

    Input:
        - User chooses game type:
             1 -> Killer Walls (die on border)
             2 -> Transparent Walls (wrap around)

        - User chooses speed level:
             1 -> Slow
             2 -> Medium
             3 -> Fast
             4 -> Ultra Fast
             Any other input defaults to Medium speed (100 ms)

    Output:
        - Sets internal members:
             gameType -> stores the selected wall mode
             speed    -> stores the calculated snake speed (system delay)

        - Displays:
             - Game title and menu
             - Prompts for game type and speed
             - Message about toggling Rainbow Snake Tail with 'R'
    */

    system("cls"); // Clear screen

    // Chose game type
    std::cout << "-------------------- SNAKE GAME -----------------\n";
    std::cout << "1 | Killer Walls (die on border)\n";
    std::cout << "2 | Transparent Walls (wrap around)\n";
    std::cout << "--> ";
    std::cin >> gameType;

    // Chose speed
    std::cout << "\nChoose Speed Level:\n";
    std::cout << "1 | Slow\n2 | Medium\n3 | Fast\n4 | Ultra Fast\n--> ";
    int choice;
    std::cin >> choice;

    // Choices for switch
    switch (choice)
    {
    case 1:
        speed = 150;
        break;
    case 2:
        speed = 100;
        break;
    case 3:
        speed = 70;
        break;
    case 4:
        speed = 40;
        break;
    default:
        speed = 100;
    }

    std::cout << "\nPress R anytime to toggle Rainbow Snake Tail!\n";
}

void Game ::draw()
{
    /*
    ------------------------------------------------------------
    Objective :
    Draws the entire game screen including:
        • Top & bottom walls
        • Side walls
        • Snake head (green)
        • Snake tail (green or rainbow)
        • Fruit (red)
        • Score and High Score

    Parameters : None
    Output     : Prints updated frame on screen each loop.
    ------------------------------------------------------------
    */

    // Moves the console cursor to the top-left corner (0,0)
    // Allows redrawing the whole game screen.
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {0, 0});

    // Array helps to select colour for tail.
    int rainbowColors[13] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};

    setColor(3); // Sets color to cyan.

    // Prints the top border using ASCII character \xDC AS IT REPRESNTS A BOX.
    for (int i = 0; i < width + 2; i++)
        std::cout << "\xDC";

    // Resets color to normal.
    setColor(7);

    std::cout << std::endl;

    for (int i = 0; i < height; i++) // Iterates through each row
    {
        for (int j = 0; j < width; j++) // Iterates through each column
        {

            if (j == 0) // Checks if we are at first column
            {
                setColor(3);         // Sets the color to cyan as we are drawing wall
                std::cout << "\xDB"; // Draws wall using ASCII 'xDB'.
                setColor(7);         // Sets color to normal so that other characters like snake or fruit do not stay cyan.
            }

            if (i == snake.head.y && j == snake.head.x) // Checks if i is equal to snake head or j equals to snake head
            {
                setColor(10);     // Sets Snake's head color to green.
                std::cout << "O"; // Prints 'O' to represent snake.
                setColor(7);
            }

            else if (i == fruit.pos.y && j == fruit.pos.x) // Checks if i or j equals to fruit position
            {
                setColor(12);     // Sets fruit color.
                std::cout << "$"; // Prints '$' to represent fruit.
                setColor(7);      // Sets color back to normal.
            }

            else // Runs only when we are not printng head or fruit
            {
                bool printed = false; // flag to check if tail is printed or not.

                for (int k = 0; k < snake.tailLength; k++)
                {
                    // Loops through all segment
                    if (snake.tail[k].x == j && snake.tail[k].y == i)
                    {

                        if (rainbowMode) // if rainbow mode is true
                        {
                            int color = rainbowColors[(rainbowIndex + k) % 6]; // Extracts a color from rainbow color.
                            setColor(color);                                   //  Sets tail color.
                            std::cout << "0";                                  //  Print snake's tail
                            setColor(7);                                       // Sets color to normal.
                        }

                        else
                        {
                            // If rainbow mode is not true the keeps color to green.
                            setColor(10);
                            std::cout << "0";
                            setColor(7); // Changes color to normal again.
                        }

                        printed = true; //  Sets printed to true.
                        break;
                    }
                }

                if (!printed)
                {                     // If wall, snake, fruit
                    std::cout << " "; // nothing is printed then it prints a space in that block.
                }
            }

            if (j == width - 1) // To print right wall
            {
                setColor(3);         // Sets color to 'cyan'
                std::cout << "\xDB"; // Prints wall.
                setColor(7);         // Sets color to normal.
            }
        }
        std::cout << std::endl; // Moves to new line.
    }

    setColor(3);

    // Prints bottom border.
    for (int i = 0; i < width + 2; i++)
    {
        std::cout << "\xDF"; // Prints block using ASCII character.
    }

    setColor(7); // Sets color back to normal.

    setColor(14);                                  // Set color to yellow
    std::cout << "\nScore = " << score;            // Prints score in yellow
    std::cout << "    High Score = " << highScore; // Prints high score.
    setColor(7);                                   // Sets color back to normal.

    // Move rainbow forward
    if (rainbowMode)
        rainbowIndex = (rainbowIndex + 1) % 200;
}

void Game ::input()
{
    /*
    -------------------------------------------------------
    Objective:
    Reads player input for controlling the snake and game features.

    How it works:
    1. Checks if a key has been pressed using _kbhit().
    2. Reads the key using _getch().
    3. Updates the snake's direction based on arrow keys or WASD:
        - 'a' or Left Arrow  : LEFT
        - 'd' or Right Arrow : RIGHT
        - 'w' or Up Arrow    : UP
        - 's' or Down Arrow  : DOWN
    4. Toggles Rainbow Mode if 'r' or 'R' is pressed.
    5. Ends game immediately if 'x' is pressed.

    Parameters:
    None (uses internal Snake and game variables)

    Output:
    - Updates snake direction
    - Updates rainbowMode
    - Can set gameOver = true
    -------------------------------------------------------
    */

    // Check if a key was pressed
    if (_kbhit())
    {
        switch (_getch())
        {
        case 'a':
        case 75:
            snake.dir = Snake::LEFT;
            break; // Move left
        case 'd':
        case 77:
            snake.dir = Snake::RIGHT;
            break; // Move right
        case 'w':
        case 72:
            snake.dir = Snake::UP;
            break; // Move up
        case 's':
        case 80:
            snake.dir = Snake::DOWN;
            break; // Move down

        case 'r':
        case 'R': // Toggle rainbow mode
            rainbowMode = !rainbowMode;
            break;

        case 'x': // End game immediately
            gameOver = true;
            break;
        }
    }
}

void Game ::logic()
{
    /*
    -------------------------------------------------------
    Objective:
    Handles the main game logic for each frame, including:
    1. Moving the snake.
    2. Checking wall collisions.
    3. Checking self-collision (snake bites itself).
    4. Checking if the snake eats the fruit and updating score.

    How it works:
    1. Calls snake.move() to update the head and tail positions.
    2. Checks wall collisions based on game type:
        - Killer Walls (gameType = 1): Game over if head hits a wall.
        - Transparent Walls (gameType = 2): Snake wraps around the screen.
    3. Loops through all tail segments to check self-collision.
    4. If the snake reaches the fruit:
        - Increases score by 10
        - Respawns fruit at a new random position
        - Increases snake's tail length

    Parameters:
    None (uses internal Snake and Fruit objects)

    Output:
    - Updates snake position, tail length, and score
    - Sets gameOver to true if collision occurs
    -------------------------------------------------------
    */

    snake.move(); // Updates snake head position acording to direction entered by user.

    if (gameType == 1)
    {
        // If game type is '1', Signifies collision with walls will end the game.
        if (snake.head.x < 0 || snake.head.x >= width || // Checks if snakes goes outside the wall boundary.
            snake.head.y < 0 || snake.head.y >= height)
            gameOver = true; // Game ends.
    }

    // if game type is '2', Snake does not dies on wall

    else
    {
        // if snake goes out from right or left side it appears again from opposite side.
        if (snake.head.x >= width)
            snake.head.x = 0; // Comes again from left side.

        if (snake.head.x < 0)
            snake.head.x = width - 1; // Snake will appear from right side.

        // if snake goes out from top or bottom side it appears again from opposite side.
        if (snake.head.y >= height)
            snake.head.y = 0; // Snake will appear from top side.

        if (snake.head.y < 0)
            snake.head.y = height - 1; // Snake will apper from bottom side.
    }

    for (int i = 0; i < snake.tailLength; i++)
    {
        if (snake.tail[i].x == snake.head.x && // Checks if snake's tail position and head position are same
            snake.tail[i].y == snake.head.y)   // if so snake bite itself and game ends.
            gameOver = true;
    }

    if (snake.head.x == fruit.pos.x && snake.head.y == fruit.pos.y)
    {                                 // Check if snake head positoin is same as fruit position
        score += 10;                  // Increase score by 10
        fruit.respawn(width, height); // Fruit moves to a random direction
        snake.tailLength++;           // Increases tail length.
    }
}

void Game ::endGame()
{
    /*
    -------------------------------------------------------
    Objective:
    Handles the actions when the game ends, including:
    1. Saving high score.
    2. Displaying Game Over screen.
    3. Showing player's score and high score.
    4. Allowing player to restart the game.

    Parameters:
    This function does not take any parameters.

    Output:
    - Updates high score file if needed.
    - Displays Game Over screen.
    -------------------------------------------------------
    */

    saveHighScore(); // Saves highscore if current score is higher.

    system("cls"); // Clear the console for a clean Game Over Screen

    Beep(300, 200); // Plays a beep sound to indicate game over.

    setColor(10); // Display Game over in Green.

    std::cout << "\n----------------- GAME OVER ------------------\n\n";

    setColor(14); // Display  player's score and high score in yellow.

    std::cout << "Score: " << score << std::endl;

    std::cout << "High Score: " << highScore << std::endl;

    setColor(7); // Reset console color.
}

void Game ::run()
{
    /*
    -------------------------------------------------------
    Objective:
    Controls the main game loop. It initializes the game,
    continuously updates game state, and ends the game
    when the player loses.

    How it works:
    1. Calls setup() to initialize game settings and screen.
    2. Enters a loop that continues until gameOver becomes true.
        - draw()   : Draws the game screen (walls, snake, fruit, score)
        - input()  : Reads player input for snake movement
        - logic()  : Updates game state (snake movement, collisions, fruit)
        - Sleep(speed) : Controls game speed
    3. After the loop ends, calls endGame() to handle game over.

    Parameters:
    None (uses internal Game class data members)

    Output:
    - Continuously updates game screen
    - Handles player input
    - Ends and restarts game if requested
    -------------------------------------------------------
    */

    // Initialize game settings and screen
    setup();

    // Game loop
    while (!gameOver)
    {
        hideCursor(); // Hides for a clean game look.
        draw();       // Draw current game state
        input();      // Get player input
        logic();      // Updates game mechanics
        Sleep(speed); // Wait for short period to control game speed.
    }

    endGame(); // Handle game over.
}
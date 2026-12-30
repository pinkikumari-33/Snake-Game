#include "Snake.h"

Snake ::Snake(int startX, int startY)
{
    /* -------------------------------------------------------
    Objective :
    Initializes snake head position to (startX, startY),
    tail length to 0, and direction to STOP.

    Parameters :
    Name : starX (Start position of snake's X cordinate), Type : integer,
    Name : starY (Start position of snake's y cordinate), Type : integer
    --------------------------------------------------------
    */

    head.x = startX;
    head.y = startY;
    tailLength = 0;
    dir = STOP; // Initial direction movement is 'stop'.
}

void Snake ::move()
{
    /*
    -------------------------------------------------------
    Objective :
    Updates the snake's position by:
    1. Moving each tail segment to the position of the segment ahead of it.
    2. Moving the head in the direction selected by the player.

    How it works :
    1. The first tail segment follows the head.
    2. Every other tail segment follows the previous one.
    3. After updating the tail, the head is moved
        LEFT, RIGHT, UP, or DOWN as selected by player.

    Parameters :
    This function takes no parameters
    (it uses the snake's current data members).

    Output :
    - Updates snake.head (new position)
    - Updates all tail segment positions
    -------------------------------------------------------
    */

    if (dir == STOP)
        return;

    tail.push_front(head); // Body follows the head
    while ((int)tail.size() > tailLength)
        tail.pop_back(); // Kept for one move after eating, so the snake grows

    // Move the head based on the current direction
    switch (dir)
    {
    case LEFT:
        head.x--;
        break;
    case RIGHT:
        head.x++;
        break;
    case UP:
        head.y--;
        break;
    case DOWN:
        head.y++;
        break;
    default:
        break;
    }
}
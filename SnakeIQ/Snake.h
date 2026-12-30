#ifndef SNAKE_H
#define SNAKE_H

#include <deque>
#include "Point.h"

class Snake
{

public:
    Point head;      // Head position of snake
    std::deque<Point> tail; // Body segments, nearest to the head first
    int tailLength;  // Stores current length of tail

    /*
    --------------------------------------------------------
    Possible movement directions of the snake
    STOP = not moving
    LEFT, RIGHT, UP, DOWN = movement directions
    --------------------------------------------------------
    */
    enum Direction
    {
        STOP = 0,
        LEFT,
        RIGHT,
        UP,
        DOWN
    };
    Direction dir;

    // Provide default arguments only here in declaration
    Snake(int startX = 0, int startY = 0);

    // Defines movements of snake.
    void move();
};

#endif

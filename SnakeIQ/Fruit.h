#ifndef FRUIT_H
#define FRUIT_H
#include "Snake.h"

class Fruit
{
public:
    Point pos;
    // Picks a random free cell. Returns false if the board is full.
    bool respawn(int width, int height, const Snake &snake);
};
#endif

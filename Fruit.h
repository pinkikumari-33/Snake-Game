#ifndef FRUIT_H
#define FRUIT_H

#include "Point.h" // Includes 'Point.h' files

// --------------------------------------------------------
// Fruit Class: Handles Fruit Position & Respawn
// --------------------------------------------------------

class Fruit
{
    /*
    Objective : Handles Fruit Position and
                Respawn.
    */

public:
    // A variable to store position of fruit
    Point pos;

    // A constructor to initialize location of fruit.
    Fruit(int x, int y);

    // A function to place fruit at random position.
    void respawn(int x, int y);
};

#endif

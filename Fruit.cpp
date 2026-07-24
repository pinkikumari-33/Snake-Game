#include "Fruit.h"  // To include class defination
#include <cstdlib> // for rand() function

// A constructor to initialize location of fruit.
Fruit:: Fruit(int width, int height)
{
    respawn(width, height);
}

void Fruit:: respawn(int width, int height)
{
    /*
    Objective :
    Places the fruit at a random position inside the game area.

    Parameters :
    Name width , Type : integer
    Name height , Type : integer
    */

    pos.x = rand() % width;  // gives a random x coordinate within the game area.
    pos.y = rand() % height; // gives a random y coordinate within the game area.
}


   

   
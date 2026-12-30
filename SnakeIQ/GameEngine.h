#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H
#include "Fruit.h"

// Game rules only: no keyboard, screen or timing code.
class GameEngine
{
public:
    const int width, height;
    bool gameOver = false;
    int score = 0;
    Snake snake;
    Fruit fruit;
    Snake::Direction moved = Snake::STOP; // Direction of the last move

    GameEngine(int w = 60, int h = 25);
    void reset();
    bool isReverse(Snake::Direction d) const;
    void setDirection(Snake::Direction d);
    void step();
};
#endif

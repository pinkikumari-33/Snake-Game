#include "GameEngine.h"
#include <algorithm>

GameEngine::GameEngine(int w, int h) : width(w), height(h) { reset(); }

void GameEngine::reset()
{
    snake = Snake(width / 2, height / 2);
    score = 0;
    gameOver = false;
    moved = Snake::STOP;
    fruit.respawn(width, height, snake);
}

bool GameEngine::isReverse(Snake::Direction d) const
{
    if (snake.tailLength == 0)
        return false;
    return (d == Snake::LEFT && moved == Snake::RIGHT) || (d == Snake::RIGHT && moved == Snake::LEFT) ||
           (d == Snake::UP && moved == Snake::DOWN) || (d == Snake::DOWN && moved == Snake::UP);
}

void GameEngine::setDirection(Snake::Direction d)
{
    if (!isReverse(d))
        snake.dir = d;
}

void GameEngine::step()
{
    if (gameOver || snake.dir == Snake::STOP)
        return;
    moved = snake.dir;
    snake.move();

    const Point &h = snake.head;
    if (h.x < 0 || h.x >= width || h.y < 0 || h.y >= height)
        gameOver = true;

    if (std::find(snake.tail.begin(), snake.tail.end(), h) != snake.tail.end())
        gameOver = true;

    if (!gameOver && h == fruit.pos)
    {
        score += 10;
        snake.tailLength++;
        if (!fruit.respawn(width, height, snake))
            gameOver = true; // Board full
    }
}

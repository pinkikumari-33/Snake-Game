#include <cassert>
#include <cstdlib>
#include <iostream>
#include "AI.h"

int main()
{
    GameEngine g(10, 10); // Wall collision
    g.setDirection(Snake::RIGHT);
    for (int i = 0; i < 5; i++)
        g.step();
    assert(g.gameOver);

    g.reset(); // Reset, food, growth, reverse
    assert(!g.gameOver && g.score == 0);
    g.setDirection(Snake::RIGHT);
    g.fruit.pos = Point(6, 5);
    g.step();
    assert(g.score == 10 && !(g.fruit.pos == g.snake.head));
    g.setDirection(Snake::LEFT);
    assert(g.snake.dir == Snake::RIGHT);

    g.reset(); // Body collision and no path
    g.snake.head = Point(0, 0);
    g.snake.tail = {Point(1, 0), Point(0, 1), Point(5, 5)};
    g.snake.tailLength = 3;
    assert(!findMove(g).found);
    g.setDirection(Snake::DOWN);
    g.step();
    assert(g.gameOver);

    for (int i = 0; i < 100; i++) // BFS and A* find paths of equal length
    {
        g.reset();
        assert(findMove(g).path.size() == findAStar(g).path.size() && findDijkstra(g).found);
    }

    for (int game = 0; game < 21; game++) // Loop strategy fills the whole board
    {
        srand(game);
        GameEngine f(game < 20 ? 10 : 60, game < 20 ? 10 : 25);
        for (long i = 0; i < 2000000 && !f.gameOver; i++)
        {
            f.setDirection(findBestMove(f).dir);
            f.step();
        }
        assert(f.gameOver && (int)f.snake.tail.size() >= f.width * f.height - 2 && f.fruit.pos.x < 0);
    }
    std::cout << "All tests passed.\n";
}

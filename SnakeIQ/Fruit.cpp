#include "Fruit.h"
#include <algorithm>
#include <cstdlib>
#include <vector>

bool Fruit::respawn(int width, int height, const Snake &snake)
{
    std::vector<Point> free;
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
        {
            Point p(x, y);
            if (!(p == snake.head) && std::find(snake.tail.begin(), snake.tail.end(), p) == snake.tail.end())
                free.push_back(p);
        }
    pos = free.empty() ? Point(-1, -1) : free[rand() % free.size()];
    return !free.empty();
}

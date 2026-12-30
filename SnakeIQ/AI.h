#ifndef AI_H
#define AI_H
#include <vector>
#include "GameEngine.h"

struct AIResult
{
    bool found = false;                  // Path to the fruit exists
    Snake::Direction dir = Snake::STOP;  // Next move
    std::vector<Point> path;             // Cells from next move to fruit
    double timeMs = 0;
    int explored = 0;                    // Cells the search examined
    bool survival = false;                // Following the loop, no shortcut
};

AIResult findMove(const GameEngine &game);     // Plain shortest path
// Safe loop through every cell, with shortcuts to the fruit (needs an even width)
AIResult findBestMove(const GameEngine &game);
AIResult findAStar(const GameEngine &game);    // Shortest path, guided by distance
AIResult findDijkstra(const GameEngine &game); // Cheapest path: open cells cost more
#endif

#ifndef RACE_H
#define RACE_H
#include <string>
#include "AI.h"

// Three boards, one per algorithm (BFS, A*, Dijkstra), advanced together.
class Race
{
    struct Runner
    {
        GameEngine game{30, 20};
        int number = 0, hungry = 0, explored = 0;
    } runners[3];
    void newGame(Runner &r);

public:
    void reset(unsigned seed);
    std::string step(int moves); // Returns JSON
private:
    unsigned seed = 1;
};
#endif

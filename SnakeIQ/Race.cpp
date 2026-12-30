#include "Race.h"
#include <cstdlib>

// Game N starts with the same food for every algorithm
void Race::newGame(Runner &r)
{
    r.number++;
    r.hungry = 0;
    srand(seed + r.number * 10007u);
    r.game.reset();
}

void Race::reset(unsigned s)
{
    seed = s;
    for (Runner &r : runners)
    {
        r.number = 0;
        newGame(r);
    }
}

static std::string cell(const Point &p) { return "[" + std::to_string(p.x) + "," + std::to_string(p.y) + "]"; }

std::string Race::step(int moves)
{
    AIResult (*search[3])(const GameEngine &) = {findMove, findAStar, findDijkstra};
    std::string out = "{\"runners\":[";
    for (int i = 0; i < 3; i++)
    {
        Runner &r = runners[i];
        std::string finished;
        for (int m = 0; m < moves; m++)
        {
            AIResult ai = search[i](r.game);
            r.explored = ai.explored;
            int before = r.game.score;
            r.game.setDirection(ai.dir);
            srand(seed + r.number * 10007u + before / 10 + 1);
            r.game.step();
            r.hungry = r.game.score > before ? 0 : r.hungry + 1;
            // A snake that circles too long without food also ends its game
            if (r.game.gameOver || r.hungry > 1200)
            {
                finished += (finished.empty() ? "" : ",") + std::to_string(r.game.score);
                newGame(r);
            }
        }
        out += std::string(i ? "," : "") + "{\"food\":" + cell(r.game.fruit.pos) + ",\"score\":" + std::to_string(r.game.score) +
               ",\"explored\":" + std::to_string(r.explored) + ",\"finished\":[" + finished + "],\"snake\":[" + cell(r.game.snake.head);
        for (const Point &p : r.game.snake.tail)
            out += "," + cell(p);
        out += "]}";
    }
    return out + "]}";
}

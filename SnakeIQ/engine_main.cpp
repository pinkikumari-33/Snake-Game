// Persistent engine: one JSON command per line on stdin, one JSON reply per line on stdout.
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include "AI.h"
#include "Race.h"

// Reads a value from a flat JSON object such as {"id":1,"cmd":"move"}
static std::string field(const std::string &json, const std::string &key)
{
    size_t p = json.find("\"" + key + "\":");
    if (p == std::string::npos)
        return "";
    p += key.size() + 3;
    if (json[p] == '"')
        p++;
    return json.substr(p, json.find_first_of("\",}", p) - p);
}

static std::string point(const Point &p)
{
    return "{\"x\":" + std::to_string(p.x) + ",\"y\":" + std::to_string(p.y) + "}";
}

int main()
{
    srand((unsigned)time(NULL));
    GameEngine game;
    bool paused = false;
    Race race;
    race.reset(1);
    const char *names[] = {"STOP", "LEFT", "RIGHT", "UP", "DOWN"};
    std::string line;

    while (std::getline(std::cin, line))
    {
        std::string cmd = field(line, "cmd");
        AIResult ai;
        if (cmd == "race")
        {
            if (field(line, "reset") == "true")
                race.reset((unsigned)std::atoi(field(line, "seed").c_str()));
            std::cout << "{\"id\":" << std::atoi(field(line, "id").c_str()) << ",\"state\":"
                      << race.step(std::atoi(field(line, "moves").c_str())) << "}" << std::endl;
            continue;
        }
        if (cmd == "start")
        {
            game.reset();
            paused = false;
        }
        else if (cmd == "pause")
            paused = !paused;
        else if (cmd == "ai" && !paused && !game.gameOver)
        {
            ai = findBestMove(game);
            game.setDirection(ai.dir);
            game.step();
        }

        std::ostringstream out;
        out << std::boolalpha << "{\"id\":" << std::atoi(field(line, "id").c_str())
            << ",\"state\":{\"width\":" << game.width << ",\"height\":" << game.height
            << ",\"snake\":[" << point(game.snake.head);

        for (const Point &p : game.snake.tail)
            out << "," << point(p);
        out << "],\"food\":" << point(game.fruit.pos) << ",\"score\":" << game.score
            << ",\"direction\":\"" << names[game.snake.dir] << "\",\"gameOver\":" << game.gameOver
            << ",\"paused\":" << paused << ",\"aiPath\":[";
            
        for (size_t i = 0; i < ai.path.size(); i++)
            out << (i ? "," : "") << point(ai.path[i]);
        out << "],\"pathFound\":" << ai.found << ",\"survival\":" << ai.survival
            << ",\"decisionTimeMs\":" << ai.timeMs << "}}";
        std::cout << out.str() << std::endl; // endl flushes, so Node gets it at once
    }
}

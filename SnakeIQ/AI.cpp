#include "AI.h"
#include <algorithm>
#include <chrono>
#include <functional>
#include <cstdlib>
#include <queue>

AIResult findMove(const GameEngine &g)
{
    auto start = std::chrono::steady_clock::now();
    AIResult result;
    const int W = g.width, H = g.height, n = (int)g.snake.tail.size();
    const int grow = g.snake.tailLength - n;

    // freeAt[cell] = first move number on which the head may enter it
    std::vector<int> freeAt(W * H, 0), dist(W * H, -1), parent(W * H, -1);
    for (int i = 0; i < n; i++)
        freeAt[g.snake.tail[i].y * W + g.snake.tail[i].x] = n - i + grow;

    const int head = g.snake.head.y * W + g.snake.head.x;
    const int goal = g.fruit.pos.y * W + g.fruit.pos.x;
    const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    std::queue<int> q;
    q.push(head);
    dist[head] = 0;

    while (!q.empty() && dist[goal] < 0)
    {
        int cur = q.front();
        q.pop();
        result.explored++;
        for (int d = 0; d < 4; d++)
        {
            Snake::Direction dir = Snake::Direction(d + 1);
            if (cur == head && g.isReverse(dir))
                continue;
            int x = cur % W + dx[d], y = cur / W + dy[d];
            if (x < 0 || x >= W || y < 0 || y >= H)
                continue;
            int next = y * W + x;
            if (dist[next] >= 0 || dist[cur] + 1 < freeAt[next])
                continue;
            dist[next] = dist[cur] + 1;
            parent[next] = cur;
            if (cur == head && result.dir == Snake::STOP)
                result.dir = dir; // Any safe move, used if there is no path
            q.push(next);
        }
    }

    if (dist[goal] > 0)
    {
        result.found = true;
        for (int c = goal; c != head; c = parent[c])
            result.path.push_back(Point(c % W, c / W));
        std::reverse(result.path.begin(), result.path.end());
        Point p = result.path.front();
        for (int d = 0; d < 4; d++)
        {
            int x = g.snake.head.x + dx[d], y = g.snake.head.y + dy[d];
            if (p == Point(x, y) && !g.isReverse(Snake::Direction(d + 1)))
                result.dir = Snake::Direction(d + 1);
        }
    }
    result.timeMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    return result;
}

namespace
{
    // Position of a cell on a loop that visits every cell once (needs an even width)
    int loopIndex(const Point &p, int W, int H)
    {
        if (p.y == 0)
            return W * (H - 1) + (W - 1 - p.x);
        return p.x * (H - 1) + (p.x % 2 == 0 ? p.y - 1 : H - 1 - p.y);
    }

    // Picks the neighbour furthest along the loop that passes neither the fruit nor the tail
    Snake::Direction loopMove(const GameEngine &g, bool &shortcut)
    {
        const int W = g.width, H = g.height, N = W * H;
        const int head = loopIndex(g.snake.head, W, H);
        auto ahead = [&](const Point &p)
        { return (loopIndex(p, W, H) - head + N) % N; };
        const int food = ahead(g.fruit.pos);
        const int tail = g.snake.tail.empty() ? N : ahead(g.snake.tail.back());
        const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
        Snake::Direction best = Snake::STOP;
        int bestStep = 0;
        for (int d = 0; d < 4; d++)
        {
            Point p(g.snake.head.x + dx[d], g.snake.head.y + dy[d]);
            if (p.x < 0 || p.x >= W || p.y < 0 || p.y >= H)
                continue;
            int step = ahead(p);
            bool allowed = step == 1 || (g.snake.tailLength < N / 2 && step <= food && step < tail - 4);
            if (allowed && step > bestStep)
            {
                bestStep = step;
                best = Snake::Direction(d + 1);
            }
        }
        shortcut = bestStep > 1;
        return best;
    }
} // namespace

AIResult findBestMove(const GameEngine &g)
{
    auto start = std::chrono::steady_clock::now();
    AIResult result;
    bool shortcut = false;
    result.dir = loopMove(g, shortcut);
    result.survival = !shortcut; // Following the loop

    GameEngine sim = g; // Preview the route to the fruit
    for (int i = 0; i < g.width * g.height && !sim.gameOver && sim.score == g.score; i++)
    {
        bool unused;
        sim.setDirection(loopMove(sim, unused));
        sim.step();
        result.path.push_back(sim.snake.head);
    }
    result.found = sim.score > g.score;
    result.timeMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    return result;
}

namespace
{
    // A* uses a distance estimate. Dijkstra instead charges extra for cells away from walls and body.
    AIResult bestFirst(const GameEngine &g, bool aStar)
    {
        auto start = std::chrono::steady_clock::now();
        AIResult result;
        const int W = g.width, H = g.height, n = (int)g.snake.tail.size(), grow = g.snake.tailLength - n;
        std::vector<int> freeAt(W * H, 0), cost(W * H, 1 << 30), steps(W * H, 0), parent(W * H, -1);
        for (int i = 0; i < n; i++)
            freeAt[g.snake.tail[i].y * W + g.snake.tail[i].x] = n - i + grow;
        const int head = g.snake.head.y * W + g.snake.head.x, goal = g.fruit.pos.y * W + g.fruit.pos.x;
        const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
        auto extra = [&](int x, int y)
        {
            for (int d = 0; d < 4; d++)
            {
                int a = x + dx[d], b = y + dy[d];
                if (a < 0 || a >= W || b < 0 || b >= H || freeAt[b * W + a] > 0)
                    return 0;
            }
            return 1;
        };
        // Smallest (priority, remaining distance) first
        typedef std::pair<std::pair<int, int>, int> Item;
        std::priority_queue<Item, std::vector<Item>, std::greater<Item>> open;
        std::vector<bool> closed(W * H, false);
        cost[head] = 0;
        open.push(Item({0, 0}, head));
        while (!open.empty())
        {
            int cur = open.top().second;
            open.pop();
            if (closed[cur])
                continue;
            closed[cur] = true;
            result.explored++;
            if (cur == goal)
                break;
            for (int d = 0; d < 4; d++)
            {
                Snake::Direction dir = Snake::Direction(d + 1);
                int x = cur % W + dx[d], y = cur / W + dy[d];
                if ((cur == head && g.isReverse(dir)) || x < 0 || x >= W || y < 0 || y >= H)
                    continue;
                int next = y * W + x;
                if (closed[next] || steps[cur] + 1 < freeAt[next])
                    continue;
                if (cur == head && result.dir == Snake::STOP)
                    result.dir = dir; // Same fallback as BFS
                int c = cost[cur] + 1 + (aStar ? 0 : extra(x, y));
                if (c >= cost[next])
                    continue;
                cost[next] = c;
                steps[next] = steps[cur] + 1;
                parent[next] = cur;
                int h = aStar ? std::abs(x - g.fruit.pos.x) + std::abs(y - g.fruit.pos.y) : 0;
                open.push(Item({c + h, h}, next));
            }
        }
        if (parent[goal] >= 0)
        {
            result.found = true;
            for (int c = goal; c != head; c = parent[c])
                result.path.push_back(Point(c % W, c / W));
            std::reverse(result.path.begin(), result.path.end());
            int x = result.path[0].x - g.snake.head.x, y = result.path[0].y - g.snake.head.y;
            result.dir = x < 0 ? Snake::LEFT : x > 0 ? Snake::RIGHT
                                           : y < 0   ? Snake::UP
                                                     : Snake::DOWN;
        }
        result.timeMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        return result;
    }
} // namespace

AIResult findAStar(const GameEngine &g) { return bestFirst(g, true); }
AIResult findDijkstra(const GameEngine &g) { return bestFirst(g, false); }

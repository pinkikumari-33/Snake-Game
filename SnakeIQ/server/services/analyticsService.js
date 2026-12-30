// Records gameplay from engine states, kept in memory until the server stops.
class AnalyticsService {
    constructor() {
        this.games = [];
        this.game = null;
        this.last = null; // Previous engine state
        this.time = 0;    // Time of the previous move; 0 after a pause
    }

    record(cmd, state) {
        if (cmd === 'start') this.game = null;
        if (cmd === 'pause') this.time = 0;
        const last = this.last;
        this.last = state;
        if (cmd !== 'ai' || state.paused || !last || last.gameOver) return;
        const [a, b] = [last.snake[0], state.snake[0]];
        if (a.x === b.x && a.y === b.y) return; // The snake did not move

        if (!this.game) {
            this.game = { score: 0, moves: 0, ms: 0, collisions: 0, aiMs: 0 };
            this.games.push(this.game);
            this.time = 0;
        }
        const g = this.game;
        const now = Date.now();
        if (this.time) g.ms += Math.min(now - this.time, 1000);
        this.time = now;
        g.score = state.score;
        g.moves++;
        if (state.gameOver && state.food.x >= 0) g.collisions++;
        g.aiMs += state.decisionTimeMs;
    }

    report() {
        const games = this.games;
        if (!games.length) return { ai: null };
        const sum = (key) => games.reduce((total, g) => total + g[key], 0);
        return {
            ai: {
                games: games.length,
                latestScore: games.at(-1).score,
                bestScore: Math.max(...games.map((g) => g.score)),
                foodCollected: sum('score') / 10,
                totalMoves: sum('moves'),
                survivalSeconds: Math.round(sum('ms') / 1000),
                collisions: sum('collisions'),
                avgDecisionMs: Number((sum('aiMs') / sum('moves')).toFixed(3)),
            }
        };
    }
}

module.exports = AnalyticsService;

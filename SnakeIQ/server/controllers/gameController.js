module.exports = (engine, analytics) => {
    const run = async (res, cmd, args) => {
        try {
            const state = await engine.send(cmd, args);
            analytics.record(cmd, state);
            res.json(state);
        } catch (error) {
            res.status(503).json({ error: error.message });
        }
    };

    return {
        start: (req, res) => run(res, 'start'),
        aiMove: (req, res) => run(res, 'ai'),
        pause: (req, res) => run(res, 'pause'),
        analytics: (req, res) => res.json(analytics.report()),
    };
};

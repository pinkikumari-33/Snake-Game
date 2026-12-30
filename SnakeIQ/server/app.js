const express = require('express');
const path = require('path');
const gameRoutes = require('./routes/gameRoutes');
const AnalyticsService = require('./services/analyticsService');

module.exports = (engine) => {

    const analytics = new AnalyticsService();
    const app = express();

    app.use(express.json({ limit: '10kb' }));
    app.use(express.static(path.join(__dirname, '..', 'public')));
    app.use('/api/game', gameRoutes(engine, analytics));

    app.post('/api/race/step', async (req, res) => {
        const { reset = false, seed = 1, moves = 1 } = req.body || {};
        if (typeof reset !== 'boolean' || !Number.isInteger(seed) || !Number.isInteger(moves) || moves < 0 || moves > 20) {
            return res.status(400).json({ error: 'Invalid race request' });
        }
        try {
            res.json(await engine.send('race', { reset, seed, moves }));
        } catch (error) {
            res.status(503).json({ error: error.message });
        }
    });
    
    app.use((req, res) => res.status(404).json({ error: 'Not found' }));
    app.use((error, req, res, next) => res.status(error.status || 500).json({ error: 'Bad request' }));
    return app;
};

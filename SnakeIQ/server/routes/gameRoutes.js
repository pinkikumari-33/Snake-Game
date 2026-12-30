const express = require('express');
const createController = require('../controllers/gameController');

module.exports = (engine, analytics) => {
    const c = createController(engine, analytics);
    const router = express.Router();
    router.post('/start', c.start);
    router.post('/ai/next-move', c.aiMove);
    router.post('/pause', c.pause);
    router.get('/analytics', c.analytics);
    return router;
};

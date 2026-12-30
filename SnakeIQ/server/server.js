const createApp = require('./app');
const EngineService = require('./services/engineService');

const port = process.env.PORT || 3000;
createApp(new EngineService()).listen(port, '127.0.0.1', () => {
    console.log(`SnakeIQ running on http://localhost:${port}`);
});

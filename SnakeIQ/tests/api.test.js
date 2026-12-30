const test = require('node:test');
const assert = require('node:assert');
const createApp = require('../server/app');
const EngineService = require('../server/services/engineService');

async function serve(engine) {
    const server = createApp(engine).listen(0);
    await new Promise((done) => server.once('listening', done));
    const url = `http://localhost:${server.address().port}/api/game/`;
    const call = async (path, body) => {
        const res = await fetch(url + path, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: typeof body === 'string' ? body : JSON.stringify(body || {}),
        });
        return { status: res.status, data: await res.json() };
    };
    return { call, close: () => { engine.stop(); server.close(); } };
}

test('gameplay, validation and process recovery', async () => {
    const engine = new EngineService();
    const { call, close } = await serve(engine);
    try {
        const start = await call('start');
        assert.strictEqual(start.data.score, 0);
        const moved = await call('ai/next-move');
        assert.notDeepStrictEqual(moved.data.snake[0], start.data.snake[0]);

        await call('pause');
        assert.deepStrictEqual((await call('ai/next-move')).data.snake, moved.data.snake);
        await call('pause');
        assert.strictEqual((await call('ai/next-move')).status, 200);

        assert.strictEqual((await call('start', '{oops')).status, 400);

        const exited = new Promise((done) => engine.child.once('exit', done));
        engine.stop();
        await exited;
        assert.strictEqual((await call('start')).status, 200);
    } finally {
        close();
    }
});

test('missing engine gives 503', async () => {
    const { call, close } = await serve(new EngineService('./no-such-engine'));
    try {
        assert.strictEqual((await call('start')).status, 503);
    } finally {
        close();
    }
});

test('race runs three boards and rejects bad input', async () => {
    const engine = new EngineService();
    const server = createApp(engine).listen(0);
    await new Promise((done) => server.once('listening', done));
    const post = (body) => fetch(`http://localhost:${server.address().port}/api/race/step`, {
        method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body)
    });
    try {
        const res = await post({ reset: true, seed: 5, moves: 3 });
        assert.strictEqual((await res.json()).runners.length, 3);
        assert.strictEqual((await post({ moves: 999 })).status, 400);
    } finally {
        engine.stop();
        server.close();
    }
});

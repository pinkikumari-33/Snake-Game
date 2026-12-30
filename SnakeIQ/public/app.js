const $ = (id) => document.getElementById(id);
const ctx = $('board').getContext('2d');
const CELL = 24;

let run = 0;         // Changing this cancels the current game loop
let playing = false;
let paused = false;
let shown = null;    // Latest state from the engine
let before = null;   // Snake positions one move earlier
let since = 0;       // When the latest state arrived

async function api(path) {
    const res = await fetch('/api/game/' + path, { method: 'POST' });
    const data = await res.json();
    if (!res.ok) throw new Error(data.error);
    return data;
}

const centre = (p) => [(p.x + 0.5) * CELL, (p.y + 0.5) * CELL];
const between = (a, b, t) => ({ x: a.x + (b.x - a.x) * t, y: a.y + (b.y - a.y) * t });

function dot(p, radius, color) {
    ctx.fillStyle = color;
    ctx.beginPath();
    ctx.arc(...centre(p), radius, 0, 2 * Math.PI);
    ctx.fill();
}

function line(points, width, color) {
    ctx.strokeStyle = color;
    ctx.lineWidth = width;
    ctx.lineCap = ctx.lineJoin = 'round';
    ctx.beginPath();
    points.forEach((p, i) => (i ? ctx.lineTo(...centre(p)) : ctx.moveTo(...centre(p))));
    ctx.stroke();
}

// Redraws every screen frame, sliding the snake between engine moves
function draw(now) {
    requestAnimationFrame(draw);
    if (!shown) return;
    const t = paused || !playing ? 1 : Math.min((now - since) / Number($('speed').value), 1);
    const s = shown.snake;
    const head = between(before[0], s[0], t);
    const body = [head, ...s.slice(1)];
    if (s.length > 1) body.push(between(before[Math.min(s.length, before.length) - 1], s[s.length - 1], t));

    ctx.clearRect(0, 0, 1440, 600);
    if ($('showPath').checked && shown.aiPath.length) line([head, ...shown.aiPath], 4, '#2aa8ff55');
    line(body, CELL - 6, '#1fae5f');
    dot(head, CELL / 2 - 1, '#39ff88');
    dot(shown.food, CELL / 2 - 3 + Math.sin(now / 200), '#ff4d6d');
}

function show(state) {
    before = shown ? shown.snake : state.snake;
    shown = state;
    since = performance.now();
    $('score').textContent = state.score;
    $('food').textContent = state.score / 10;
    $('direction').textContent = state.direction === 'STOP' ? '–' : state.direction;
    $('time').textContent = state.decisionTimeMs.toFixed(3) + ' ms';
    $('path').textContent = state.direction === 'STOP' ? '–' : state.survival ? 'Following safe loop' : 'Taking a shortcut';
    $('status').textContent = !state.gameOver ? 'AI playing' : state.food.x < 0 ? 'Board filled. AI wins' : 'Game over';
}

function fail(error) {
    run++;
    playing = false;
    $('status').textContent = `Connection problem: ${error.message}. Press Start`;
}

// One request at a time: the next move is scheduled after the reply arrives
async function tick(id) {
    if (id !== run) return;
    const asked = performance.now();
    try {
        const state = await api('ai/next-move');
        if (id !== run) return;
        playing = !state.gameOver;
        show(state);
        if (!playing) return showStats();
        setTimeout(() => tick(id), Math.max(0, Number($('speed').value) - (performance.now() - asked)));
    } catch (error) {
        if (id === run) fail(error);
    }
}

async function start() {
    const id = ++run;
    try {
        const state = await api('start');
        if (id !== run) return;
        playing = true;
        paused = false;
        shown = null;
        $('pause').textContent = 'Pause';
        show(state);
        tick(id);
    } catch (error) {
        fail(error);
    }
}

async function togglePause() {
    if (!playing) return;
    const id = ++run;
    try {
        const state = await api('pause');
        if (id !== run) return;
        paused = state.paused;
        $('pause').textContent = paused ? 'Resume' : 'Pause';
        $('status').textContent = paused ? 'Paused' : 'AI playing';
        if (paused) showStats();
        else tick(id);
    } catch (error) {
        fail(error);
    }
}

function end() {
    if (!playing) return;
    run++;
    playing = false;
    $('pause').textContent = 'Pause';
    $('status').textContent = `Game ended. Final score ${shown.score}`;
    showStats();
}

const LABELS = {
    games: 'Games', latestScore: 'Latest score', bestScore: 'Best score', foodCollected: 'Food collected',
    totalMoves: 'Total moves', survivalSeconds: 'Survival time (s)', collisions: 'Collisions',
    avgDecisionMs: 'Average decision (ms)'
};

async function showStats() {
    try {
        const stats = await (await fetch('/api/game/analytics')).json();
        $('stats').replaceChildren(...Object.entries(LABELS).map(([key, label]) => {
            const row = document.createElement('tr');
            for (const value of [label, stats.ai?.[key]]) row.insertCell().textContent = value ?? '–';
            return row;
        }));
    } catch {
        $('status').textContent = 'Statistics are unavailable. Check the server.';
    }
}

$('start').onclick = start;
$('restart').onclick = start;
$('pause').onclick = togglePause;
$('end').onclick = end;
requestAnimationFrame(draw);
showStats();

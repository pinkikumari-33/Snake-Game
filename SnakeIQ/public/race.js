const $ = (id) => document.getElementById(id);
const NAMES = ['BFS', 'A*', 'Dijkstra (hugs walls and body)'];
let run = 0;
let tops = [[], [], []];
let live = [0, 0, 0]; // Scores of unfinished games

const lanes = NAMES.map((name) => {
    const box = document.createElement('section');
    box.innerHTML = '<h2></h2><canvas width="360" height="240"></canvas><p></p><h3>Top 10 games</h3><ol></ol>';
    box.querySelector('h2').textContent = name;
    $('lanes').append(box);
    return { ctx: box.querySelector('canvas').getContext('2d'), info: box.querySelector('p'), list: box.querySelector('ol') };
});

function rank(i, scores) {
    tops[i] = [...tops[i], ...scores].sort((a, b) => b - a).slice(0, 10);
    lanes[i].list.replaceChildren(...tops[i].map((score) => Object.assign(document.createElement('li'), { textContent: score })));
}

function draw(i, r) {
    const { ctx, info } = lanes[i];
    const cell = ([x, y], color) => { ctx.fillStyle = color; ctx.fillRect(x * 12 + 1, y * 12 + 1, 10, 10); };
    ctx.clearRect(0, 0, 360, 240);
    r.snake.forEach((p, n) => cell(p, n ? '#1fae5f' : '#39ff88'));
    cell(r.food, '#ff4d6d');
    info.textContent = `Score ${r.score}. Cells searched last move: ${r.explored}`;
}

function finish() {
    run++;
    live.forEach((score, i) => rank(i, [score])); // Unfinished games count too
    live = [];
    const best = tops.map((t) => t[0] || 0);
    const max = Math.max(...best);
    const winners = NAMES.filter((_, i) => best[i] === max);
    $('status').textContent = winners.length > 1
        ? `Tie at ${max}: ${winners.join(' and ')}`
        : `${winners[0]} wins with ${max}`;
}

$('start').onclick = async () => {
    const id = ++run;
    const seed = Math.floor(Math.random() * 1e6);
    const end = Date.now() + $('time').value * 1000;
    tops = [[], [], []];
    live = [0, 0, 0];
    tops.forEach((_, i) => rank(i, []));
    let reset = true;
    while (id === run && Date.now() < end) {
        try {
            const res = await fetch('/api/race/step', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ reset, seed, moves: Number($('moves').value) }),
            });
            if (!res.ok) throw new Error();
            const { runners } = await res.json();
            if (id !== run) return;
            reset = false;
            runners.forEach((r, i) => { draw(i, r); rank(i, r.finished); live[i] = r.score; });
            $('status').textContent = `${Math.ceil(Math.max(0, end - Date.now()) / 1000)} seconds left`;
            await new Promise((done) => setTimeout(done, 40));
        } catch {
            run++;
            $('status').textContent = 'Race stopped: the engine did not respond. Check the server.';
        }
    }
    if (id === run) finish();
};
$('end').onclick = () => { if (live.length) finish(); };

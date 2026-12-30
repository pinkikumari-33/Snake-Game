const { spawn } = require('child_process');
const path = require('path');
const readline = require('readline');

const DEFAULT_BINARY = path.join(__dirname, '..', '..',
    process.platform === 'win32' ? 'snake-engine.exe' : 'snake-engine');

// Keeps one C++ process alive and matches each reply to its request by id.
class EngineService {
    constructor(binary = DEFAULT_BINARY, timeoutMs = 2000) {
        Object.assign(this, { binary, timeoutMs, child: null, pending: new Map(), nextId: 1 });
    }

    start() {
        const child = spawn(this.binary, [], { stdio: ['pipe', 'pipe', 'inherit'] });
        this.child = child;
        const fail = () => {
            if (this.child !== child) return;
            this.child = null; // The next request starts a fresh process (and a new game)
            for (const request of this.pending.values()) request.reject(new Error('Engine unavailable'));
            this.pending.clear();
        };
        child.on('error', fail);
        child.on('exit', fail);
        child.stdin.on('error', fail);
        readline.createInterface({ input: child.stdout }).on('line', (line) => {
            try {
                const { id, state } = JSON.parse(line);
                this.pending.get(id)?.resolve(state);
                this.pending.delete(id);
            } catch {
                console.error('Invalid engine output:', line);
            }
        });
    }

    send(cmd, args = {}) {
        if (!this.child) this.start();
        const id = this.nextId++;
        return new Promise((resolve, reject) => {
            const timer = setTimeout(() => this.stop(), this.timeoutMs);
            this.pending.set(id, {
                resolve: (value) => { clearTimeout(timer); resolve(value); },
                reject: (error) => { clearTimeout(timer); reject(error); },
            });
            this.child.stdin.write(JSON.stringify({ id, cmd, ...args }) + '\n');
        });
    }

    stop() {
        this.child?.kill();
    }
}

module.exports = EngineService;

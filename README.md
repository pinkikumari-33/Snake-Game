## Snake Game (C++ Console Edition)

#### A classic Snake game built in C++ for the Windows console, featuring two wall modes, four speed levels, a persistent high score, and a toggleable rainbow snake tail.
---

## Table of Contents

- [Features](#features)
- [Demo Preview](#demo-preview)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Building the Project](#building-the-project)
  - [Using g++ (MinGW)](#using-g-mingw)
  - [Using Visual Studio](#using-visual-studio)
- [How to Play](#how-to-play)
- [Controls](#controls)
- [Game Modes](#game-modes)
- [High Score](#high-score)
- [Architecture Overview](#architecture-overview)
- [Known Limitations](#known-limitations)
- [Future Improvements](#future-improvements)
- [License](#license)

---

## Features

-  **Classic Snake gameplay** rendered directly in the Windows console
- **Two wall modes** — Killer Walls (die on border) or Transparent Walls (wrap around)
- **Four speed levels** — Slow, Medium, Fast, and Ultra Fast
- **Rainbow tail mode** — toggle a cycling rainbow color effect on the snake's body in real time
- **Persistent high score** — automatically saved to and loaded from `highscore.txt`
-  **Colored console rendering** — snake head, tail, and fruit
- **Audio feedback** — a beep sound plays on game over

## Demo Preview

<p align="center">
  <img src="images/img1.png" width="45%">
  <img src="images/img2.png" width="45%">
</p>

## Project Structure

```
Sanke Game/
├── main.cpp         # Entry point — seeds RNG and starts the game loop
├── Game.h / .cpp    # Core game engine: setup, rendering, input, logic, game-over screen
├── Snake.h / .cpp   # Snake class: head/tail positions, direction, movement
├── Fruit.h / .cpp   # Fruit class: position and respawn logic
├── Point.h          # Lightweight (x, y) coordinate structure used across classes
├── Utlis.h / .cpp   # Console color helper utility
└── highscore.txt    # Stores the persisted high score between sessions
```

## Requirements

This project uses the **Windows API** (`windows.h`, `conio.h`) for console rendering, input handling, and sound, so it **only builds and runs on Windows**.

- Windows OS
- A C++ compiler that supports the Windows headers, such as:
  - [MinGW-w64](https://www.mingw-w64.org/) (`g++`)
  - Microsoft Visual C++ (via Visual Studio or the Build Tools)
- C++11 or later

## Building the Project

### Using g++ (MinGW)

From the project directory, compile all source files together:

```bash
g++ main.cpp Game.cpp Snake.cpp Fruit.cpp Utlis.cpp -o SnakeGame.exe
```

Then run the executable:

```bash
./SnakeGame.exe
```

### Using Visual Studio

1. Create a new **Empty C++ Console Application** project.
2. Add all `.h` and `.cpp` files from the `Sanke Game` folder to the project.
3. Build the solution (`Ctrl + Shift + B`).
4. Run with `Ctrl + F5`.

> **Note:** Ensure `highscore.txt` is present in the same directory as the compiled executable so the high score can be loaded and saved correctly.

## How to Play

On launch, you'll be prompted to configure your game:

1. **Choose a wall mode** — Killer Walls or Transparent Walls
2. **Choose a speed level** — Slow, Medium, Fast, or Ultra Fast

Guide the snake to eat fruit (`$`) to grow longer and increase your score, while avoiding collisions with the walls (if enabled) and your own tail.

## Controls

| Key(s)              | Action              |
|----------------------|---------------------|
| `W` / Up Arrow       | Move Up             |
| `A` / Left Arrow     | Move Left           |
| `S` / Down Arrow     | Move Down           |
| `D` / Right Arrow    | Move Right          |
| `R`                  | Toggle Rainbow Tail |
| `X`                  | Quit / End Game     |

## Game Modes

| Mode | Description |
|------|-------------|
| **Killer Walls** | The game ends immediately if the snake's head touches any wall. |
| **Transparent Walls** | The snake wraps around and reappears on the opposite side of the board when it crosses a boundary. |

## High Score

- The high score is read from `highscore.txt` when the game starts.
- If the file doesn't exist, the high score defaults to `0`.
- At the end of each game, the score is compared against the saved high score, and the file is updated only if the new score is higher.

## Architecture Overview

The project follows a simple object-oriented design with clear separation of concerns:

- **`Point`** — a minimal reusable struct-like class representing 2D coordinates, used by both `Snake` and `Fruit`.
- **`Snake`** — owns the head position, an array of tail segments, the current direction, and the movement logic.
- **`Fruit`** — owns its position and knows how to respawn randomly within the board.
- **`Game`** — orchestrates everything: console setup, the game loop (`draw` → `input` → `logic`), collision detection, scoring, and high score persistence.
- **`Utlis`** — a small helper module for setting console text color.

The main loop in `Game::run()` follows a standard game-loop pattern:

```
setup() → while (!gameOver) { draw(); input(); logic(); Sleep(speed); } → endGame()
```

## Known Limitations

- **Windows-only**: relies on `windows.h` and `conio.h`, so it won't compile on Linux/macOS without porting (e.g., to `ncurses`).
- **Fixed-size tail array**: the snake's tail is capped at 200 segments (`Point tail[200]` in `Snake.h`).
- **Single high score entry**: only the top score is stored — there's no leaderboard or per-player history.
- No pause functionality once the game has started.
---

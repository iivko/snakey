# 🐍 AI Snake

Classic Snake, written from scratch in **C** with **SDL3** — plus a **Q-learning** agent
that learns to play it by itself.

> ### ⚠️ IF SOMEBODY IS WATCHING THIS, DON'T TAKE THIS CODE AS AN EXAMPLE OF GOOD OR NORMAL ENGINEERING!
> `You've been warned.`
>
> No vibe coding. Every line here is hand-written.
> Except the README, because yeah.

---

## 🤖 The AI Version

This repo has an evil twin: [**PR #1 — the AI version**](https://github.com/iivko/snakey/pull/1),
written entirely by **Claude (Fable 5)** on the `ai-impementation` branch. Same game, same
6-bit brain — but optimized end to end:

- Fixes three latent bugs (instant-death spawns, an off-grid growth segment that could
  scribble outside the framebuffer, food spawning on top of the snake)
- Tuned learning — `ε` decays `1.0 → 0.001`, `γ = 0.95`, exact danger bits
- **Turbo training** (~120k steps/sec), a window-title HUD, and a Q-table that persists
  to disk between runs
- Trains to **~45 apples per life** (best: 178) in about a second of wall-clock time

It's a draft PR **on purpose** and will never be merged — `main` stays hand-written, per
the repo's no-AI-code rule. The two versions exist to be compared, so go compare them.

---

## Screenshots

| AI playing | AI chasing food |
| :--------: | :-------------: |
| ![AI Snake](img/ai-snake-1.png) | ![AI Snake](img/ai-snake-2.png) |

The red squares are the snake, the yellow one is the apple, and the window runs on a
custom software framebuffer (no sprites, no textures — just pixels).

---

## Features

- Snake game hand-rolled in C on top of an SDL3 software framebuffer
- **Player mode** — drive the snake yourself with `WASD`
- **AI mode** — a Q-learning agent takes over and learns as it plays
- Toggle between the two live, mid-game
- Static SDL3 build — one self-contained binary

---

## Controls

| Key     | Action                          |
| ------- | ------------------------------- |
| `Space` | Start / pause                   |
| `M`     | Toggle Player ⇄ AI mode         |
| `W`     | Up (player mode)                |
| `S`     | Down (player mode)              |
| `A`     | Left (player mode)              |
| `D`     | Right (player mode)             |

---

## How the AI works

The agent uses **tabular Q-learning** — a small table of "how good is each move in each
situation" that it fills in through trial and error.

**State** (6 bits → 64 possible states), all relative to the direction the snake is facing:

- danger straight / right / left  — is the next cell a wall or my own body?
- food straight / right / left    — which way is the apple?

**Actions** (3): turn left, go straight, turn right. Only relative turns exist, so the
snake can never reverse 180° into itself.

**Rewards:**

| Event        | Reward |
| ------------ | -----: |
| Eat an apple |  `+100` |
| Die          |  `−100` |
| Any step     |   `−1` |

Each move updates the table with the Bellman equation using a learning rate `α = 0.1`,
a discount factor `γ = 0.9`, and an exploration rate `ε = 0.5`.

---

## Build & run

You need SDL3 built **statically** first (it installs into `sdl3/`):

```bash
cd SDL
cmake -B build -DCMAKE_INSTALL_PREFIX="$PWD/../sdl3" -DSDL_STATIC=ON -DSDL_SHARED=OFF
cmake --build build
cmake --install build
cd ..
```

Build dependencies for Linux: <https://wiki.libsdl.org/SDL3/README-linux#build-dependencies>

Then build and run the game:

```bash
make build   # compiles everything and links libSDL3.a statically
make run     # ./snake
```

Other targets: `make format` (clang-format), `make lint` (clang-tidy), `make clean`.

---

## Project layout

| File           | What it does                                        |
| -------------- | --------------------------------------------------- |
| `main.c`       | Entry point — seeds RNG, starts the loop            |
| `loop.c`       | Main game loop, input handling, mode switching      |
| `snake.c`      | Snake movement, growth, collisions, food, reset     |
| `q_learning.c` | State encoding, reward, and the Q-learning update   |
| `graphics.c`   | SDL3 window + software framebuffer rendering        |
| `config.c`     | Grid config and small RNG / math helpers            |

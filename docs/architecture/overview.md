# Architecture overview

My Hunter is a classic single-threaded, real-time **game loop** program. There
is no engine and no global state: a single `hun_t` structure holds everything
and is passed to every function.

## The big picture

```
main()                         src/main.c
  │  parse arguments (-h / usage)
  └─ run_game()                src/main.c
       │  calloc(hun_t)                    ← zero-initialised state
       │  call()                           ← set up everything
       │    └─ call1() ─ call2() ─ call3() ← window, textures, sounds, font
       │        (any load fails → stderr + return 84)
       │
       └─ while (window is open):          ← the game loop
            ├─ even(win)                   src/main.c   (handle events)
            └─ display(win)                src/main.c   (update + draw)
                 └─ clock1(win)            src/update.c (fixed-step logic)
                      ├─ hunt_bird / hunt_bird1   src/game.c   (shots)
                      └─ mv_bird / mv_bird1       src/update.c (movement)
       │
       └─ destroy(win)                     src/resources.c (free everything)
```

## Three phases

Every game — this one included — is built from three phases:

### 1. Setup

`call()` seeds the RNG and fills in the window size, scales and sprite-sheet
rectangles, then chains into `call1() → call2() → call3()` which:

- load every texture, the font, the music and the shot sound (through the
  [safe loaders](/architecture/resources)),
- create the sprites and bind them to their textures,
- create the render window and apply one-time settings (frame-rate limit,
  hidden system cursor, score font, looping music).

If **any** resource fails to load, the chain returns `84` and the game shuts
down cleanly with a message — it never runs with half-loaded state.

### 2. The loop

While the window is open, each iteration:

1. **`even()`** drains the event queue (closing the window on request).
2. **`display()`** reads the mouse, advances the fixed-step logic via
   `clock1()`, then clears, draws and presents the frame.

See [The game loop](/architecture/game-loop) for the timing model.

### 3. Teardown

`destroy()` frees every SFML resource, the score buffer and the state struct
itself. It is safe to call on a partially built state, so the setup error path
reuses it.

## Data flow

```
                    ┌─────────────────────────┐
   user input  ───▶ │  even()   (events)      │
                    ├─────────────────────────┤
   sfClock     ───▶ │  clock1() (fixed step)  │ ───▶ mutates hun_t
   mouse       ───▶ │  display()(every frame) │      (positions, score…)
                    ├─────────────────────────┤
                    │  draw calls             │ ───▶ window (pixels on screen)
                    └─────────────────────────┘
```

Everything reads from and writes to the same `hun_t`. Continue with
[the game loop](/architecture/game-loop), or jump to the
[state reference](/reference/state).

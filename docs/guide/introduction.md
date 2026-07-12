# Introduction

**My Hunter** is a small 2D shooting game inspired by the classic
[Duck Hunt](https://en.wikipedia.org/wiki/Duck_Hunt) (1985). You are a hunter
armed with a mouse crosshair: birds fly across the screen, and your job is to
aim and shoot them to raise your score.

It started life as an [EPITECH](https://www.epitech.eu/) first-year project
(`B-MUL-100`, *my_hunter*), whose goals were to learn how to:

- open and manage a window with **events**,
- handle **mouse input**,
- draw **animated sprites** from **sprite sheets**,
- move and animate elements **independently of the machine's speed**,
- and structure a small real-time program cleanly.

## Why read this documentation?

The game is intentionally small (a few hundred lines of C), which makes it a
good, complete example of the moving parts of a CSFML game:

| You want to understand… | Read |
| ----------------------- | ---- |
| The big picture | [Architecture overview](/architecture/overview) |
| How a frame is produced | [The game loop](/architecture/game-loop) |
| How the window closes / input is read | [Event handling](/architecture/events) |
| How things get drawn | [Rendering](/architecture/rendering) |
| How assets are loaded and freed | [Resource management](/architecture/resources) |
| What data the game keeps | [Game state (`hun_t`)](/reference/state) |
| What each file does | [Modules](/reference/modules) |

## Technology

- **Language:** C (built with `-std=gnu11`, `-Wall -Wextra`)
- **Graphics/audio:** [CSFML 2.5](https://www.sfml-dev.org/download/csfml/), the
  C binding of SFML
- **Build:** a `Makefile` (`all`, `clean`, `fclean`, `re`, `run`)
- **Platform:** Linux / WSLg (any X11 display)

## Design principles

- **No global state.** All game data lives in one `hun_t` structure that is
  passed to every function.
- **Frame-rate independence.** Rendering runs as fast as allowed, but gameplay
  only advances on a fixed `sfClock` tick, so the game feels the same on any
  machine.
- **Fail loudly, not fatally.** A missing asset, bad argument or failed
  allocation prints a clear message to `stderr` and exits with code `84`
  instead of crashing.
- **One responsibility per file.** See [Modules](/reference/modules).

<h1 align="center">🦆 My Hunter</h1>

<p align="center">
  <em>The Duck Hunt Legacy — a small 2D shooting game written in C with CSFML.</em>
</p>

<p align="center">
  <img alt="Language: C"      src="https://img.shields.io/badge/language-C-blue.svg">
  <img alt="Graphics: CSFML"  src="https://img.shields.io/badge/graphics-CSFML%202.5-8A2BE2.svg">
  <img alt="Build: Makefile"  src="https://img.shields.io/badge/build-Makefile-brightgreen.svg">
  <img alt="Memory: leak-free" src="https://img.shields.io/badge/AddressSanitizer-clean-success.svg">
  <img alt="Platform: Linux"  src="https://img.shields.io/badge/platform-Linux-lightgrey.svg">
</p>

<p align="center">
  <img src="docs/public/gameplay.png" alt="My Hunter gameplay" width="640">
</p>

---

## Table of contents

- [About](#about)
- [Features](#features)
- [Controls](#controls)
- [Repository structure](#repository-structure)
- [Architecture](#architecture)
- [Dependencies](#dependencies)
- [Installation](#installation)
- [Build](#build)
- [Run](#run)
- [Run with Docker](#run-with-docker)
- [Command reference](#command-reference)
- [Troubleshooting](#troubleshooting)
- [Developer documentation](#developer-documentation)
- [Authors](#authors)

---

## About

**My Hunter** is a small video game inspired by the classic **Duck Hunt** (1985).
You play a hunter armed with a mouse crosshair: birds fly across the screen and
your job is to aim and shoot them to raise your score.

It was originally an [EPITECH](https://www.epitech.eu/) first-year graphics
project (`B-MUL-100`, *my_hunter*), and has since been cleaned up into a small,
robust, well-documented reference for making a 2D game with **C** and **CSFML**
(the C binding of [SFML](https://www.sfml-dev.org/)).

The whole game state lives in a single structure that is threaded through every
function, so there is **no global state**, and animation is timed by an
`sfClock` so movement speed does **not** depend on your machine's frame rate.

## Features

- 🎯 **Mouse-driven shooting** — click to shoot the birds under your crosshair.
- 🐦 **Two animated birds** rendered from **sprite sheets** (a duck flying
  left-to-right and a smaller bird rising up the screen).
- 🕒 **Frame-rate-independent** animation, timed with `sfClock` and capped with
  a frame-rate limit so it never lags or runs too fast.
- 🔢 **Live score** drawn with a TrueType font in the top-left corner.
- 🔊 **Background music** and a **shot sound effect**.
- 🖱️ A custom **crosshair** that follows the mouse (the system cursor is hidden).
- ❌ **Clean window closing** through SFML events.
- 🧾 A `-h` help screen describing the game and its controls.
- 🧠 **Memory-clean**: verified with AddressSanitizer (no leaks in the game
  code) and hardened against missing assets, bad arguments and failed
  allocations (it exits with code `84` and a clear message instead of crashing).

## Controls

| Input          | Action                     |
| -------------- | -------------------------- |
| **Mouse move** | Move the crosshair         |
| **Left click** | Shoot                      |
| **Close window** | Quit the game            |

Run `./my_hunter -h` to print this in the terminal.

## Repository structure

```
.
├── assets/              # Game resources (images, sound, font)
│   ├── background.png   #  - sky / tree / grass background
│   ├── duck.png         #  - duck sprite sheet (3 frames)
│   ├── bird.png         #  - small bird sprite sheet (3 frames)
│   ├── crosshair.png    #  - mouse crosshair
│   ├── hit.png          #  - "hit" marker shown where a bird is shot
│   ├── font.ttf         #  - font used to draw the score
│   ├── music.ogg        #  - looping background music
│   └── shot.ogg         #  - shot sound effect
├── include/
│   └── my_hunter.h      # Game state (hun_t) and every function prototype
├── src/
│   ├── main.c           # Entry point, setup, event handling, game loop, render
│   ├── update.c         # Cursor/hit setup, bird movement, fixed-step timing
│   ├── game.c           # Score formatting, shooting/collision, final setup
│   ├── resources.c      # Safe asset loading + full teardown
│   └── help.c           # The -h screen and string output helpers
├── docs/                # VitePress developer documentation site
├── Makefile             # Build rules: all, clean, fclean, re, run
├── Dockerfile           # Reproducible build & run image
├── docker-compose.yml   # Runs the game with the host display forwarded
└── README.md
```

Each `src/*.c` file owns one responsibility; the header is the single source of
truth for the shared state and the API between files.

## Architecture

The program is a classic real-time game loop:

```
main()
  └─ run_game()
       ├─ calloc(hun_t)                 # zero-initialised game state
       ├─ call() → call1() → call2() → call3()
       │      └─ load textures, font, sounds, music; create window
       │         (any failure → stderr message + exit code 84)
       └─ while (window is open):
              ├─ even()      # poll & handle events (close the window)
              └─ display()   # update mouse, tick the clock, draw the frame
                     └─ clock1()  # every ~0.1s: move birds, resolve shots
       └─ destroy()                     # free every resource, then the state
```

- **State** — a single `hun_t` (see [`include/my_hunter.h`](include/my_hunter.h))
  holds the window, clock, all SFML resources and the geometry (positions,
  scales, sprite-sheet rectangles).
- **Timing** — `display()` runs every rendered frame, but game logic in
  `clock1()` only advances when the `sfClock` has elapsed ~0.1s, so the game
  behaves the same on fast and slow machines.
- **Rendering** — background, birds, crosshair, hit marker and score are drawn
  every frame between `sfRenderWindow_clear` and `sfRenderWindow_display`.

A deeper walkthrough lives in the [developer documentation](#developer-documentation).

## Dependencies

- A C compiler (`gcc` or `clang`)
- `make`
- **CSFML 2.5** (graphics, window, system, audio) and its runtime dependencies
  (SFML, OpenAL, FreeType)
- An **X11 / display server** to show the window (any Linux desktop, or WSLg on
  Windows)

## Installation

Install CSFML with your package manager:

**Debian / Ubuntu**
```bash
sudo apt update
sudo apt install build-essential libcsfml-dev
```

**Fedora**
```bash
sudo dnf install gcc make CSFML-devel
```

**Arch Linux**
```bash
sudo pacman -S base-devel csfml
```

**macOS (Homebrew)**
```bash
brew install csfml
```

> Prefer not to install anything on your machine? Use the
> [Docker workflow](#run-with-docker) instead.

## Build

```bash
make          # build ./my_hunter
make re       # rebuild from scratch
make clean    # remove object files (build/)
make fclean   # remove object files and the binary
```

The build uses strict warnings (`-Wall -Wextra`) and compiles cleanly.

## Run

The game loads its assets from `assets/`, so run it **from the project root**:

```bash
./my_hunter          # play
./my_hunter -h       # print help and exit
make run             # build (if needed) and launch
```

## Run with Docker

Useful if you don't want to install CSFML locally. The game is graphical, so the
container needs to reach an X server on your host.

### The easy way — `make docker`

```bash
make docker          # build the image and run the game
make docker-build    # only build the image
make docker-run      # run an already-built image (no rebuild)
make docker-clean    # remove the built image
```

`make docker` is written to survive the two most common Docker headaches:

- **A remote/SSH Docker context** (e.g. a `mecamate-robot` context pointing at
  another machine) would otherwise hijack the build. The target pins the local
  daemon with `--context default`. Override it if needed:
  `make docker DOCKER_CONTEXT=<name>`.
- **You're not in the `docker` group.** The local socket then needs root, so the
  target transparently falls back to `sudo` (you may be asked for your
  password). To avoid `sudo` permanently, add yourself to the group once:
  ```bash
  sudo usermod -aG docker "$USER"    # then restart WSL / log out and back in
  ```

### The manual way — `docker compose`

```bash
docker context use default    # if a remote context is active (see above)
xhost +local:                 # allow local containers to use your display
docker compose up --build     # build the image and run the game
```

On **WSLg** (Windows) the display defaults already match (`DISPLAY=:0`, X socket
in `/tmp/.X11-unix`).

## Command reference

| Command                     | What it does                                  |
| --------------------------- | --------------------------------------------- |
| `make`                      | Build the `my_hunter` binary                  |
| `make re`                   | Clean everything and rebuild                  |
| `make clean`                | Remove `build/` object files                  |
| `make fclean`               | Remove object files **and** the binary        |
| `make run`                  | Build if needed, then launch the game         |
| `make docker`               | Build the image and run the game in Docker    |
| `make docker-build`         | Build the Docker image only                   |
| `make docker-run`           | Run an already-built image (no build)         |
| `make docker-clean`         | Remove the built Docker image                 |
| `make docs`                 | Serve the documentation site locally          |
| `./my_hunter`               | Play the game                                 |
| `./my_hunter -h`            | Print the help screen                         |
| `docker compose up --build` | Build & run in a container                    |

## Troubleshooting

| Symptom | Cause & fix |
| ------- | ----------- |
| `cannot open asset '...'` then exit 84 | You launched the binary from the wrong directory. Run it from the project root so `assets/` is reachable. |
| `SFML/Graphics.h: No such file or directory` | CSFML dev headers are missing — install `libcsfml-dev` (see [Installation](#installation)). |
| `cannot open shared object file: libcsfml-...` | The CSFML **runtime** libraries are missing; install the `libcsfml-*` runtime packages (they come with `libcsfml-dev`). |
| No window appears under Docker | The container can't reach your display. Run `xhost +local:` and make sure `DISPLAY` is set. |
| `Setting vertical sync not supported` | Harmless message from the graphics driver (common on WSLg); the game still runs. |
| No sound | Optional. `make docker` forwards PulseAudio when a host socket exists (sound works on WSLg); natively, make sure your audio server is running. |
| `An internal OpenAL call failed ... AL_INVALID_OPERATION` | Harmless — no audio device is reachable (typical in a container). Gameplay is unaffected. The image sets `ALSOFT_DRIVERS=...,null` to silence it; native runs with a sound card never show it. |
| `docker ... ssh: Could not resolve hostname tekpi` (or another host) | A **remote Docker context** is active. Use the local daemon: `docker context use default`, or just run `make docker` (it pins `--context default`). |
| `permission denied ... /var/run/docker.sock` | Your user isn't in the `docker` group. Use `make docker` (auto-`sudo`), run `sudo docker ...`, or `sudo usermod -aG docker "$USER"` then restart WSL. |
| `npm install` fails with `UNC paths are not supported` / `\\wsl.localhost\...` | In WSL you're running the **Windows** `npm`. Check with `command -v npm` — if it's under `/mnt/c/...`, install a **Linux** Node inside WSL (see below). `make docs` detects this and tells you. |

## Developer documentation

A full developer guide — architecture, module-by-module reference, the main
loop, event handling, rendering, resource management and a contribution guide —
is available as a **VitePress** site in [`docs/`](docs/):

```bash
make docs             # from the repo root: installs deps and serves the site
# or, manually:
cd docs && npm install
npm run docs:dev      # local preview at http://localhost:5173
npm run docs:build    # static site in docs/.vitepress/dist
```

> **WSL note:** VitePress needs a **Linux** Node 18+. If `command -v npm` points
> to `/mnt/c/...` you're using the *Windows* Node, which cannot build a WSL path
> (`npm install` fails with `UNC paths are not supported`). Install a Linux Node
> inside WSL — the quickest is [nvm](https://github.com/nvm-sh/nvm):
> ```bash
> curl -o- https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.1/install.sh | bash
> exec $SHELL           # reload your shell
> nvm install 20        # docs/.nvmrc pins Node 20
> ```

## Authors

- **Jordan Amouzoun** — original author ([EPITECH](https://www.epitech.eu/)).

Cleanup, hardening and documentation performed as a maintenance pass on the
original project.

---

<p align="center"><sub>Made for learning — have fun shooting some pixels. 🦆</sub></p>

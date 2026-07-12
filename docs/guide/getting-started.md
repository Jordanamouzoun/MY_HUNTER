# Getting started

This page gets you from a fresh clone to a running game.

## Prerequisites

- A C compiler (`gcc` or `clang`) and `make`
- **CSFML 2.5** (graphics, window, system, audio)
- An X11 display (any Linux desktop, or WSLg on Windows)

## Install CSFML

::: code-group

```bash [Debian / Ubuntu]
sudo apt update
sudo apt install build-essential libcsfml-dev
```

```bash [Fedora]
sudo dnf install gcc make CSFML-devel
```

```bash [Arch]
sudo pacman -S base-devel csfml
```

```bash [macOS]
brew install csfml
```

:::

## Build

```bash
make          # build ./my_hunter
```

Other targets:

| Command | Effect |
| ------- | ------ |
| `make re` | Rebuild from scratch |
| `make clean` | Remove `build/` object files |
| `make fclean` | Remove object files **and** the binary |
| `make run` | Build if needed, then launch |

The build is compiled with `-Wall -Wextra` and is warning-free.

## Run

The game loads its assets from `assets/`, so run it **from the project root**:

```bash
./my_hunter          # play
./my_hunter -h       # print the help screen and exit
```

## Run with Docker

If you'd rather not install CSFML, build and run inside a container. The game is
graphical, so the container must reach an X server on your host.

```bash
make docker          # build the image and run the game (recommended)
```

`make docker` pins the **local** Docker context (so a remote/SSH context can't
hijack it) and automatically uses `sudo` if you're not in the `docker` group.
Prefer the manual route?

```bash
docker context use default    # if a remote context is active
xhost +local:                 # allow local containers to use your display
docker compose up --build
```

On **WSLg** the display defaults already match (`DISPLAY=:0`, socket in
`/tmp/.X11-unix`).

::: warning WSL + Node
The documentation site needs a **Linux** Node 18+. If `command -v npm` shows a
`/mnt/c/...` path, you're using the *Windows* Node and `npm install` will fail
with `UNC paths are not supported`. Install a Linux Node inside WSL (e.g. with
[nvm](https://github.com/nvm-sh/nvm)); `make docs` detects the Windows Node and
tells you how to fix it.
:::

## Verifying memory safety

The game is regularly checked with **AddressSanitizer**. To reproduce, compile
the sources with the sanitizer and run (temporarily bound the loop, or just
close the window):

```bash
gcc -g -fsanitize=address,undefined -Iinclude src/*.c \
    -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm \
    -o my_hunter_asan
./my_hunter_asan
```

No leaks or undefined behaviour originate from the game's own code.

## Next steps

- Learn how it works: [Architecture overview](/architecture/overview)
- Look up a function or field: [Reference](/reference/state)

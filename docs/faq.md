# FAQ

## The game exits immediately with `cannot open asset '...'`

The game loads its files from the `assets/` folder **relative to the current
directory**, so it must be launched from the project root:

```bash
./my_hunter                 # OK   - launched from the repo root
cd assets && ../my_hunter   # FAIL - assets/ is no longer reachable
```

## `SFML/Graphics.h: No such file or directory` when building

The CSFML development headers aren't installed. Install `libcsfml-dev` (Debian/
Ubuntu) or the equivalent for your distro — see
[Getting started](/guide/getting-started#install-csfml).

## `error while loading shared libraries: libcsfml-...`

The CSFML **runtime** libraries are missing at run time. Installing
`libcsfml-dev` pulls them in; on a minimal system install the `libcsfml-*`
runtime packages too.

## Why does it print `Setting vertical sync not supported`?

That's a harmless message from the graphics driver (common under WSLg). The game
uses a frame-rate limit rather than vsync and runs normally.

## There's no sound

Audio is optional and the game runs fine without it. Make sure your audio server
is running; under Docker, PulseAudio is forwarded automatically by `make docker`
(and by `docker-compose.yml`) when a host socket exists — on WSLg you should get
sound. A missing audio *device* won't crash the game, but a missing sound
**file** will make it exit with code `84`.

## I see `An internal OpenAL call failed ... alSourcePlay ... AL_INVALID_OPERATION`

This is **harmless** and means the environment has **no reachable audio
device** — most commonly inside a Docker container without audio forwarding.
The game still renders and plays; only the sound is missing, and SFML logs one
line per attempted sound.

The container image sets `ALSOFT_DRIVERS=pulse,alsa,null`, which makes OpenAL
fall back to a silent device so these messages stop. If you still see them:

- Run with `make docker` (it forwards PulseAudio and sets the fallback), or
- forward audio yourself (`-v /mnt/wslg/PulseServer:/tmp/pulse-native -e
  PULSE_SERVER=unix:/tmp/pulse-native` on WSLg), or
- just ignore them — they don't affect gameplay.

Running natively on a machine with a working sound card, you won't see this.

## Why not use `printf` / `sprintf`?

The project brief restricts the C library functions you may use to a small list
(`malloc`, `free`, `write`, `rand`, …). `printf`/`sprintf` are not on it, so
output goes through `write`-based helpers (`my_putstr`, `my_puterr`) and the
score is formatted by hand in [`score_to_str`](/reference/functions#score-to-str).

## What does exit code `84` mean?

It's the project's convention for "an error occurred" (as opposed to `0` for
success). The game returns `84` on bad arguments, a failed allocation or a
missing asset.

## Can I resize the window?

The window is created resizable, but the sprites are positioned in fixed
coordinates, so gameplay is designed around the default 800×600. Resizing won't
crash it.

## How do I know it's really leak-free?

Build it with AddressSanitizer and play a bit (see
[Getting started](/guide/getting-started#verifying-memory-safety)). No leaks or
invalid accesses come from the game's own code.

## `docker compose up` fails trying to reach a remote host

Your active Docker **context** points at another machine (you'll see something
like `ssh: Could not resolve hostname ...`). Switch to the local daemon:

```bash
docker context use default
```

Or just run `make docker`, which pins `--context default` for you. If you then
get `permission denied ... /var/run/docker.sock`, you're not in the `docker`
group — `make docker` falls back to `sudo` automatically, or add yourself once
with `sudo usermod -aG docker "$USER"` and restart WSL.

## `npm install` fails with `UNC paths are not supported`

You're running the **Windows** `npm` from inside WSL (its path is under
`/mnt/c/...`). It can't operate on a `\\wsl.localhost\...` path. Install a
**Linux** Node 18+ inside WSL — the quickest is
[nvm](https://github.com/nvm-sh/nvm):

```bash
curl -o- https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.1/install.sh | bash
exec $SHELL           # reload the shell
nvm install 20        # docs/.nvmrc pins Node 20
```

Then `command -v npm` should show a path under your home directory, and
`make docs` (or `cd docs && npm install`) will work. Running `make docs` with the
Windows Node prints this same guidance.

## Why are some names odd (`mario`, `jomp`, `goal`)?

They're inherited from the original student project and kept for continuity. The
header groups and comments them so their purpose is clear; see
[Game state](/reference/state).

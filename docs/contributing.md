# Contributing

Contributions are welcome — this project doubles as a learning reference, so
clarity matters as much as correctness.

## Getting set up

```bash
git clone https://github.com/Jordanamouzoun/MY_HUNTER.git
cd MY_HUNTER
sudo apt install build-essential libcsfml-dev   # or your distro's equivalent
make
./my_hunter
```

See [Getting started](/guide/getting-started) for other platforms and Docker.

## Before you open a pull request

1. **It compiles cleanly.** `make re` must succeed with **no warnings**
   (`-Wall -Wextra` are on by default).
2. **It's memory-clean.** Build with AddressSanitizer and exercise your change:

   ```bash
   gcc -g -fsanitize=address,undefined -Iinclude src/*.c \
       -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm \
       -o my_hunter_asan
   ./my_hunter_asan
   ```

   No new leaks or undefined-behaviour reports from the game's code.
3. **Assets are freed.** Anything you `*_create` / `load_*` must be released in
   [`destroy`](/architecture/resources#teardown).
4. **Errors are handled.** New resource loads should go through the safe loaders
   and propagate failure (return `EXIT_ERROR`) rather than dereferencing `NULL`.

## Coding conventions

- **C**, built with `-std=gnu11`.
- Keep functions **small and single-purpose**; factor helpers out (as `static`)
  when a function grows past ~20 lines.
- **No global variables** — thread the `hun_t` state through parameters.
- No `printf`/`sprintf`: use `my_putstr` / `my_puterr` and format by hand.
- Match the existing brace and indentation style.
- Add a one-line comment when a piece of logic isn't obvious (e.g. the timing
  maths in `clock1`).

## Where things live

| Change | File |
| ------ | ---- |
| Game loop / window / rendering | `src/main.c` |
| Movement, timing, cursor/hit setup | `src/update.c` |
| Shooting, scoring, score text | `src/game.c` |
| Loading / freeing assets | `src/resources.c` |
| Help text and output helpers | `src/help.c` |
| Shared state & prototypes | `include/my_hunter.h` |

## Ideas for future work

- A lives / game-over system (the `-h` text once mentioned lives that never
  existed — a natural feature to add).
- Multiple levels and increasing difficulty.
- Persisting the high score to a file.
- A start / title screen (a title sprite used to be loaded but never shown).
- Clearer field names in `hun_t` (kept as-is for now for continuity).

## Documentation

This site lives in `docs/` and is built with
[VitePress](https://vitepress.dev/):

```bash
cd docs
npm install
npm run docs:dev      # live preview
npm run docs:build    # static build → docs/.vitepress/dist
```

When you change behaviour, please update the relevant page here too.

# My Hunter — Maintenance & Hardening Report

This report documents the maintenance pass performed on the original
`my_hunter` project: what was wrong, what changed, and what remains. The goal
was to turn a working-but-fragile student delivery into a clean, robust,
memory-safe and well-documented reference project **without changing how the
game plays**.

All findings were verified with real tooling:

- **AddressSanitizer + UndefinedBehaviorSanitizer** (`-fsanitize=address,undefined`)
- Strict compilation (`-Wall -Wextra -std=gnu11`)
- Live play-testing on WSLg (with captured screenshots)

---

## 1. Executive summary

| Metric | Before | After |
| ------ | ------ | ----- |
| Memory leaked (100 frames, ASan) | **20,018,652 bytes** in 205 allocations | **0 bytes** from game code¹ |
| Compiler warnings (`-Wall -Wextra`) | 1 (`my_putstr`) + broken build | **0** |
| Uninitialised reads | Yes (score buffer, `pos_bird1`, whole struct) | None |
| Crash on missing asset | Yes (NULL dereference) | Clean message + exit 84 |
| Working `Makefile` | Partially (broken variables/rules) | Correct `all/clean/fclean/re/run` |
| Repository size (assets) | ~810 KB with dead files | ~416 KB (dead/dup assets removed) |
| Documentation | None | README + VitePress site |

> ¹ Two 112-byte allocations remain at exit, both inside the graphics/audio
> driver libraries (`<unknown module>`, no game frames in the stack). They are
> one-time driver initialisations outside the program's control.

---

## 2. Bugs fixed

### 2.1 Memory bugs (critical)

| # | Location | Problem | Fix |
| - | -------- | ------- | --- |
| M1 | `hunter3.c: main1()` | Allocated **200 KB every frame** (`2 × malloc(100000)`), never freed — the `free()` calls sat *after* `return` (dead code). ~12 MB leaked per second at 60 FPS. | Replaced by `score_to_str()` which writes into a single 16-byte buffer owned by the state; no per-frame allocation. |
| M2 | `hunter3.c: main1()` | Returned a buffer that was **never null-terminated**; when the score was `0` the conversion loop never ran, so `sfText_setString` read uninitialised heap. | `score_to_str()` always null-terminates and handles `0` explicitly. |
| M3 | `hunter.c: main()` | Game state allocated with `malloc` (uninitialised); fields such as `pos_bird1` were read before being set. | Allocated with `calloc` (zeroed) and NULL-checked. |
| M4 | `hunter.c: display()` | `win->str` was reassigned every frame to a fresh `main1()` allocation, leaking the previous buffer (and the one from `call3`). | Single reused buffer; formatted in place each frame. |
| M5 | `hunter3.c: destroy()` | Never freed the score `sfText`, the `sfFont`, the score buffer, or the state struct itself. | `destroy()` now frees all of them and `free(win)`. |
| M6 | `hunter.c: main()` | `malloc(win)` ran **before** the `-h` check, leaking the state whenever `-h` was passed. | State is only allocated inside `run_game()`, after argument handling. |
| M7 | everywhere | No allocation was ever checked for `NULL`. | `calloc` result checked; file-loaders checked and propagated. |

### 2.2 Correctness & logic bugs

| # | Location | Problem | Fix |
| - | -------- | ------- | --- |
| C1 | `des.c: my_putstr()` | Declared `int` but returned nothing → undefined behaviour (compiler warning). | Returns the number of bytes written. |
| C2 | init | `srand()` was never called, so `rand()` produced the **same bird pattern every run**. | Seeded with `srand(time(NULL))` at startup. |
| C3 | `main()` | `-h` matched any argument starting with `-h` (e.g. `-help`). | Exact `"-h"` match; other misuse prints usage to stderr and returns 84. |
| C4 | `des.c: describ()` | The help text described a **"three lives" system that does not exist**. | Rewritten to describe the real controls. |
| C5 | `main()` | Fell off the end without returning; no error code on failure. | Returns `0` on success, `84` on error, per the subject. |

### 2.3 Robustness bugs

| # | Location | Problem | Fix |
| - | -------- | ------- | --- |
| R1 | all `*_createFromFile` | A missing texture/font/music/sound produced a `NULL` that was then dereferenced (e.g. `sfMusic_play(NULL)`), crashing the game. | Safe loaders (`load_texture/font/music/sound_buffer`) report the missing file on stderr and return `NULL`; `call/call1/call2/call3` propagate the failure and the game exits with 84. |
| R2 | argument parsing | Any unexpected argument was ignored. | Unknown/extra arguments print a usage message to stderr and return 84. |

---

## 3. Performance improvements

| Change | Effect |
| ------ | ------ |
| Added `sfRenderWindow_setFramerateLimit(60)` | Bounds the render loop; removes needless CPU spin (the loop was previously uncapped). |
| Removed the per-frame 200 KB allocation (M1) | Eliminates ~12 MB/s of allocator churn and the leak. |
| Moved one-time setup out of `display()` | `sfText_setFont`, `sfMusic_setLoop`, `sfMusic_play` and `sfRenderWindow_setMouseCursorVisible` were being re-applied **every frame**; they now run once at setup. |

---

## 4. Cleanup & refactoring

- **Repository layout** reorganised from a flat directory into `src/`,
  `include/`, `assets/` with descriptive file names (history preserved via
  `git mv`).
- **Dead code / resources removed**: the `star` sprite (loaded, positioned,
  never drawn); duplicate/unused images (`je.png` 342 KB, `je2.png`,
  `hunt.png` == `jeu.png`, `star.png`); the empty
  `coding-style-reports.log`.
- **Header cleaned**: removed 8 unused fields (`win`, `pst`, `evening`,
  `txt_start`, `spt_start`, `scl_start`, `pos_start`, `posi_mouse`) and dead
  prototypes (`menu`, `mv_rect`, `main1`); added missing ones (`mv_bird`,
  `mv_bird1`, `call1`); grouped and documented every field; added named
  constants (`WIN_WIDTH`, `WIN_HEIGHT`, `WIN_TITLE`, `FRAMERATE`, `EXIT_OK`,
  `EXIT_ERROR`).
- **Separation of responsibilities**: resource loading and teardown moved into a
  dedicated `src/resources.c`; large functions split into small `static`
  helpers.
- **Build system**: the `Makefile` was broken — `OB = $(SRCS:.c=.o)` referenced
  an undefined variable, and `clean` deleted `*.0` (zero) instead of `*.o`. It
  was rewritten with proper object compilation into `build/`, strict warnings,
  `-lm`, and working `all/clean/fclean/re` plus a convenience `run` target.

---

## 5. Files changed

### Renamed / moved (history preserved)

```
hunter.c   → src/main.c          my.h            → include/my_hunter.h
hunter2.c  → src/update.c        je3.png         → assets/background.png
hunter3.c  → src/game.c          je1.png         → assets/duck.png
des.c      → src/help.c          im.png          → assets/bird.png
                                 psn.png         → assets/crosshair.png
                                 titi.png        → assets/hit.png
                                 mario.ogg       → assets/music.ogg
                                 mario_jump.ogg  → assets/shot.ogg
                                 font.TTF        → assets/font.ttf
```

### Added

```
src/resources.c        Dockerfile              docs/  (VitePress site)
.gitignore             docker-compose.yml      README.md
.dockerignore          REPORT.md               docs/public/gameplay*.png
```

### Removed

```
je.png  je2.png  hunt.png  jeu.png  star.png  coding-style-reports.log
```

### Modified

```
Makefile   include/my_hunter.h   src/main.c   src/update.c   src/game.c   src/help.c
```

---

## 6. Architecture decisions

- **Preserve behaviour, not warts.** The original structure (a single `hun_t`
  state threaded through `call/call1/call2/call3`, the `display` loop, the
  `hunt_bird` logic) was kept intact. Changes are surgical fixes and cleanups,
  not a rewrite, so the game plays exactly as before.
- **Error propagation over `exit()`.** The subject's allowed-function list does
  not include `exit`, so failures return `84` up the call chain to `main`
  rather than aborting. This is also cleaner and testable.
- **`calloc` + NULL-tolerant teardown.** Zero-initialising the state means every
  CSFML `*_destroy` (which is a no-op on `NULL`) can run safely on a partially
  built state, so a single `destroy()` handles both normal exit and the setup
  error path.
- **No `sprintf`.** The score is formatted by hand (`score_to_str`) because the
  subject restricts the usable C library functions.
- **Kept historical names.** Field/function names (`mario`, `jomp`, `goal`,
  `call2`…) were retained for continuity with the original author's work;
  clarity is provided through comments and documentation instead of a mass
  rename.

---

## 7. Known limitations / remaining items

- **112 bytes still reported by LeakSanitizer** at exit, in two allocations
  whose stacks are entirely inside driver libraries (`<unknown module>`). They
  are one-time global initialisations by the graphics/audio stack and are not
  reachable from the game's code. They can be silenced with an LSan suppression
  file if a perfectly empty report is required.
- **`sfText_create` / `sfSound_create` / `sfClock_create`** are not NULL-checked.
  These allocate a C++ object with `new`; on exhaustion they abort via an
  exception rather than returning `NULL`, so a check would not help. The
  file-based loaders that *do* return `NULL` are all checked.
- **The window is resizable** but sprites use fixed coordinates (original
  behaviour). Gameplay is designed around 800×600.
- **Field names** remain historical (see decision above) — a future pass could
  rename them for readability.

---

## 8. Recommendations for future work

1. **Lives / game-over loop** — the old help text referenced lives; adding a
   real lives system (a bird escaping costs a life) would round out the game.
2. **Levels & difficulty ramp** — speed up birds or add more of them over time.
3. **Persistent high score** — store the best score in a file (`open/read/write`
   are allowed).
4. **Title / start screen** — a title sprite used to be loaded but never shown;
   a proper menu would use it.
5. **Continuous integration** — a CI job running `make` under `-Wall -Wextra`
   and an ASan smoke test would keep the project clean.
6. **Config file / CLI options** — window size, volume and frame rate could be
   made configurable.

---

*Every change above was committed in small, self-contained steps; see the git
history for the exact diffs.*

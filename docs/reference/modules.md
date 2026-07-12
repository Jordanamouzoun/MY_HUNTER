# Modules

Each source file owns one responsibility. The header
`include/my_hunter.h` is the single source of truth for the shared state and the
API between files.

## `src/main.c`

Program entry point and the game loop.

| Function | Role |
| -------- | ---- |
| `main` | Parse arguments (`-h`, usage), then run the game |
| `run_game` *(static)* | Allocate state, set up, loop, tear down |
| `call` / `call1` | Configure geometry, load bird/background textures, create the window |
| `even` | Poll and handle window events |
| `display` | Update the mouse & score, tick the clock, draw the frame |
| `setup_window` *(static)* | One-time settings (frame-rate, cursor, font, music) |
| `bind_birds` *(static)* | Create and texture the background/bird sprites |
| `is_help` *(static)* | Exact `-h` argument test |

## `src/update.c`

Cursor/hit-marker setup, movement and the fixed-step timing.

| Function | Role |
| -------- | ---- |
| `call2` | Load music + cursor/hit textures, build their sprites, chain into `call3` |
| `setup_cursor_sprite` / `setup_kill_sprite` *(static)* | Build those two sprites |
| `mv_bird` | Move the duck and advance its sprite-sheet frame |
| `mv_bird1` | Move the small bird and advance its frame |
| `clock1` | Fixed-step tick: run shooting + movement every ~0.1 s |

## `src/game.c`

Gameplay: score formatting, remaining setup, and shooting.

| Function | Role |
| -------- | ---- |
| `score_to_str` | Convert the score to a string (no `sprintf`) |
| `call3` | Allocate the score buffer, load the font + shot sound |
| `hunt_bird` | Hit test + scoring for the duck |
| `hunt_bird1` | Hit test + scoring for the small bird |

## `src/resources.c`

Safe asset loading and full teardown.

| Function | Role |
| -------- | ---- |
| `load_texture` / `load_font` / `load_music` / `load_sound_buffer` | Load an asset, report failure on stderr, return `NULL` on error |
| `report_missing` *(static)* | Format the "cannot open asset" message |
| `destroy` | Free every resource, the score buffer and the state |
| `destroy_visuals` *(static)* | Free sprites, textures, text and font |

## `src/help.c`

The `-h` screen and low-level output helpers.

| Function | Role |
| -------- | ---- |
| `describ` | Print the help / controls screen to stdout |
| `my_putstr` | Write a string to stdout, return its length |
| `my_puterr` | Write a string to stderr |
| `my_putchar` *(static)* | Write a single byte to stdout |

## `include/my_hunter.h`

- The `hun_t` [state structure](/reference/state).
- Configuration macros: `WIN_WIDTH`, `WIN_HEIGHT`, `WIN_TITLE`, `FRAMERATE`,
  `EXIT_OK`, `EXIT_ERROR`.
- Every function prototype, grouped by the file that defines it.

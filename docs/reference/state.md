# Game state — `hun_t`

All game data lives in a single structure, declared in
[`include/my_hunter.h`](https://github.com/Jordanamouzoun/MY_HUNTER/blob/main/include/my_hunter.h).
One instance is allocated (zero-initialised) in `run_game()` and threaded
through every function, so there is **no global state**.

```c
typedef struct hun {
    /* Timing */
    sfClock *clock;
    sfTime times;
    float seconds;

    /* Window and events */
    sfRenderWindow *window;
    sfVideoMode video_mode;
    sfEvent event;

    /* Score display */
    int goal;
    char *str;
    sfText *score;
    sfFont *record;

    /* Audio */
    sfMusic *mario;
    sfSound *jump;
    sfSoundBuffer *jomp;

    /* Textures / Sprites / Rectangles / Positions & scales ... */
} hun_t;
```

## Fields by group

### Timing

| Field | Type | Purpose |
| ----- | ---- | ------- |
| `clock` | `sfClock *` | Drives the fixed-step gameplay tick |
| `times` | `sfTime` | Elapsed time read from `clock` each tick |
| `seconds` | `float` | `times` converted to tenths of a second |

### Window and events

| Field | Type | Purpose |
| ----- | ---- | ------- |
| `window` | `sfRenderWindow *` | The game window / render target |
| `video_mode` | `sfVideoMode` | Window size and bit depth (800×600×32) |
| `event` | `sfEvent` | Filled by `sfRenderWindow_pollEvent` |

### Score display

| Field | Type | Purpose |
| ----- | ---- | ------- |
| `goal` | `int` | The current score (number of birds hit) |
| `str` | `char *` | 16-byte buffer holding the score as text |
| `score` | `sfText *` | The drawable score |
| `record` | `sfFont *` | Font used to render the score |

### Audio

| Field | Type | Purpose |
| ----- | ---- | ------- |
| `mario` | `sfMusic *` | Looping background music |
| `jump` | `sfSound *` | The shot sound instance |
| `jomp` | `sfSoundBuffer *` | Sample data backing `jump` |

### Textures & sprites

There is one `sfTexture *` (`txt_*`) and one `sfSprite *` (`spt_*`) per visible
object: `ground` (background), `bird` (duck), `bird1` (small bird), `cursor`
(crosshair) and `kill` (hit marker).

### Rectangles, positions & scales

| Field | Type | Purpose |
| ----- | ---- | ------- |
| `rect_grd`, `rect_bird`, `rect_bird1`, `rect_kill` | `sfIntRect` | The current sprite-sheet frame for each sprite |
| `pos_mouse` | `sfVector2i` | Mouse position in the window |
| `pos_*` / `scl_*` | `sfVector2f` | Position and scale of each sprite |

## Naming note

Some field names are historical (`mario`, `jump`, `jomp`, `record`, `goal`,
`str`). They are kept to stay faithful to the original project; the grouped
comments in the header explain what each one actually does. See
[Contributing](/contributing) if you'd like to propose clearer names.

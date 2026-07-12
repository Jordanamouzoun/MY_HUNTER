# Key functions

A closer look at the functions worth understanding. For the full list see
[Modules](/reference/modules).

## `run_game`

```c
static int run_game(void);
```

Owns the game's lifetime: allocates the zero-initialised state, runs setup
(`call`), enters the loop, and always tears down with `destroy`. Returns
`EXIT_OK` (0) on a clean exit or `EXIT_ERROR` (84) if allocation or setup fails.

## `call` / `call1` / `call2` / `call3`

```c
int call(hun_t *win);
int call1(hun_t *win);
int call2(hun_t *win);
int call3(hun_t *win);
```

The setup chain. `call` fills in geometry and seeds the RNG, then the chain
loads resources, builds sprites and creates the window. Each returns `84` if a
resource it is responsible for fails to load, so the whole chain aborts cleanly.
See [Resource management](/architecture/resources).

## `even`

```c
void even(hun_t *win);
```

Drains the event queue each frame and closes the window on `sfEvtClosed`.
Details in [Event handling](/architecture/events).

## `display`

```c
void display(hun_t *win);
```

Produces one frame: refresh the score text, move the crosshair to the mouse,
tick the fixed-step logic (`clock1`), then clear/draw/present. See
[Rendering](/architecture/rendering).

## `clock1`

```c
void clock1(hun_t *win);
```

The timing gate. Reads the `sfClock` and only runs movement + shooting when
~0.1 s has elapsed, keeping the game frame-rate independent. See
[The game loop](/architecture/game-loop).

## `mv_bird` / `mv_bird1`

```c
void mv_bird(hun_t *win);
void mv_bird1(hun_t *win);
```

Advance each bird's position and sprite-sheet frame. A bird that leaves the
screen respawns at the opposite edge with a random cross-axis position (via
`rand()`, which is why the RNG is seeded at startup).

## `hunt_bird` {#hunt-bird}

```c
void hunt_bird(hun_t *win);
void hunt_bird1(hun_t *win);
```

The shooting logic. While the left button is held, they test whether the mouse
is inside the bird's bounding box; on a hit they place the "hit" marker,
increment the score and send the bird off-screen to respawn.

```c
if (sfMouse_isButtonPressed(sfMouseLeft)) {
    sfSound_play(win->jump);
    if (mouse is within the duck's box) {
        win->pos_kill = win->pos_bird;       // show the hit marker
        sfSprite_setPosition(win->spt_kill, win->pos_kill);
        win->goal++;                         // score up
        win->pos_bird.x = 900;               // push off-screen → respawn
    }
}
```

## `score_to_str`

```c
void score_to_str(int nb, char *dst);
```

Converts a non-negative integer into a decimal string in `dst` (which must hold
at least 12 bytes). `sprintf` is not allowed by the project subject, so the
digits are produced least-significant-first, reversed into `dst`, and
null-terminated. `0` is handled explicitly.

::: warning Historical bug
The original version of this function (`main1`) allocated **200 KB every frame
and never freed it**, and returned a buffer that was never null-terminated —
causing a large memory leak and reads of uninitialised memory. The rewrite fixes
both. See the project report for details.
:::

## `my_putstr` / `my_puterr`

```c
int my_putstr(char const *str);   // stdout, returns the number of bytes written
void my_puterr(char const *str);  // stderr
```

Minimal output helpers built on `write`, used for the `-h` screen and for error
messages. They avoid `printf`, which is outside the project's allowed functions.

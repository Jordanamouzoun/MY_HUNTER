# The game loop

The heart of the program is the loop in `run_game()`:

```c
while (sfRenderWindow_isOpen(win->window)) {
    even(win);       // handle input / window events
    display(win);    // update state + render one frame
}
```

This runs as fast as the frame-rate limit allows. But if gameplay advanced once
per rendered frame, birds would move faster on a fast computer. To avoid that,
**rendering and logic are decoupled**.

## Two clocks, two rates

| Concern | Where | Rate |
| ------- | ----- | ---- |
| Rendering | `display()` | Every frame, capped at `FRAMERATE` (60) |
| Game logic | `clock1()` | Every ~0.1 s of wall-clock time |

`display()` is called every frame, but the movement and shooting logic inside
it only fires when enough real time has passed:

```c
void clock1(hun_t *win)
{
    win->times = sfClock_getElapsedTime(win->clock);
    win->seconds = win->times.microseconds / 100000.0;   // 100000 µs = 0.1 s
    if (win->seconds > 1.0) {                             // ≥ ~0.1 s elapsed?
        hunt_bird(win);
        hunt_bird1(win);
        mv_bird(win);
        mv_bird1(win);
        sfClock_restart(win->clock);
    }
}
```

Because the tick is driven by an `sfClock` (wall-clock time), the birds take the
same real time to cross the screen whether you render at 30 or 300 FPS. This is
exactly what the project brief means by *"animations should not depend on the
speed of your computer"*.

::: tip Reading the timing
`sfTime.microseconds` is the elapsed time in microseconds. Dividing by `100000`
converts it into *tenths of a second*, so `> 1.0` means *"at least ~0.1 s has
elapsed since the last tick"*.
:::

## What a frame does

Every call to `display()`:

1. Formats the score into text (`score_to_str` → `sfText_setString`).
2. Reads the mouse position and moves the crosshair sprite to it.
3. Calls `clock1()` — which advances gameplay only on a tick.
4. Clears the window, draws the background, birds, crosshair, hit marker and
   score, then presents the frame.

See [Rendering](/architecture/rendering) for the draw order, and
[Event handling](/architecture/events) for how input and window closing work.

## Frame-rate limiting

Once, at setup, the game caps the frame rate:

```c
sfRenderWindow_setFramerateLimit(win->window, FRAMERATE);  // 60
```

This keeps CPU usage reasonable and satisfies the brief's recommendation of a
*limited frame rate that can be computed without lagging*.

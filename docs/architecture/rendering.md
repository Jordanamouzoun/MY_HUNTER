# Rendering

Rendering happens entirely in `display()`, following the standard SFML
**clear → draw → display** cycle.

## The draw cycle

```c
sfRenderWindow_clear(win->window, sfBlue);
sfRenderWindow_drawSprite(win->window, win->spt_ground, NULL);
sfRenderWindow_drawSprite(win->window, win->spt_bird, NULL);
sfRenderWindow_drawSprite(win->window, win->spt_cursor, NULL);
sfRenderWindow_drawSprite(win->window, win->spt_bird1, NULL);
sfRenderWindow_drawSprite(win->window, win->spt_kill, NULL);
sfRenderWindow_drawText(win->window, win->score, NULL);
sfRenderWindow_display(win->window);
```

- **`clear`** wipes the back buffer to a solid colour (blue, as a fallback sky).
- **`draw`** paints each object onto the back buffer, **in order** — later draws
  appear on top.
- **`display`** swaps the back buffer to the screen (double buffering avoids
  flicker).

### Draw order (bottom → top)

| Layer | Sprite | Source |
| ----- | ------ | ------ |
| 1 | Background (sky/tree/grass) | `background.png` |
| 2 | Duck | `duck.png` |
| 3 | Crosshair | `crosshair.png` |
| 4 | Small bird | `bird.png` |
| 5 | Hit marker | `hit.png` |
| 6 | Score text | `font.ttf` |

The background is drawn first so everything else sits on top of it; the score is
drawn last so it is always readable.

## Sprite-sheet animation

Both birds are single images containing several frames side by side. Only a
rectangular window into the texture is shown at a time, and advancing that
rectangle each tick produces the flap animation:

```c
// mv_bird: cycle the duck's 3 frames of 110 px
if (win->rect_bird.left == 220)
    win->rect_bird.left = 0;
else
    win->rect_bird.left += 110;
sfSprite_setTextureRect(win->spt_bird, win->rect_bird);
```

The `sfIntRect` (`left`, `top`, `width`, `height`) selects which frame of the
sheet is visible. Because the rectangle only moves on the fixed-step tick, the
animation speed is frame-rate independent, just like movement.

## Movement, scaling and the score

- **Movement** — each tick updates `pos_bird` / `pos_bird1` and calls
  `sfSprite_setPosition`. A bird that leaves the screen respawns at the opposite
  edge with a random cross-axis position.
- **Scaling** — sprites are scaled at setup with `sfSprite_setScale` (e.g. the
  crosshair is shrunk to 10%). This is the "scaling element" the brief asks for.
- **Score** — `score_to_str()` turns the integer score into a string (without
  `sprintf`, which the subject forbids), which is pushed to the `sfText` and
  drawn each frame.

See [Resource management](/architecture/resources) for how these textures, the
font and sounds are loaded and freed.

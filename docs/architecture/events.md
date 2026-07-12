# Event handling

There are two kinds of input in My Hunter:

1. **Window events** — polled from a queue (e.g. the user closing the window).
2. **Real-time input** — the mouse position and button state, read directly.

## Window events

`even()` drains the SFML event queue every frame and reacts to the ones we care
about:

```c
void even(hun_t *win)
{
    while (sfRenderWindow_pollEvent(win->window, &win->event)) {
        if (win->event.type == sfEvtClosed)
            sfRenderWindow_close(win->window);
    }
}
```

- `sfRenderWindow_pollEvent` returns `sfTrue` and fills `win->event` for each
  pending event, then `sfFalse` when the queue is empty — hence the `while`.
- On `sfEvtClosed` (the user clicked the window's close button) we close the
  window. That makes `sfRenderWindow_isOpen` return false, so the game loop
  ends and `destroy()` runs. This satisfies the brief's requirement that *the
  window must be closed using events*.

::: info Why a queue?
Window events (resize, close, focus, key press…) are **discrete** and can arrive
between frames, so SFML buffers them in a queue you drain each frame. Mouse
position, by contrast, is a **continuous** state better read directly — see
below.
:::

## Real-time mouse input

The crosshair follows the mouse. Each frame, `display()` reads the pointer
position relative to the window:

```c
win->pos_mouse = sfMouse_getPositionRenderWindow(win->window);
win->pos_cursor.x = win->pos_mouse.x;
win->pos_cursor.y = win->pos_mouse.y;
sfSprite_setPosition(win->spt_cursor, win->pos_cursor);
```

Shooting is checked on the fixed-step tick using the button state:

```c
if (sfMouse_isButtonPressed(sfMouseLeft)) {
    ...
}
```

`sfMouse_isButtonPressed` reports the button's **current** state (not a queued
event), which is why it's read inside the gameplay tick together with the last
known mouse position. The collision test lives in
[`hunt_bird` / `hunt_bird1`](/reference/functions#hunt-bird).

## The system cursor

The OS cursor is hidden once at setup so only the in-game crosshair is visible:

```c
sfRenderWindow_setMouseCursorVisible(win->window, sfFalse);
```

# Controls

| Input            | Action              |
| ---------------- | ------------------- |
| **Mouse move**   | Move the crosshair  |
| **Left click**   | Shoot               |
| **Close window** | Quit the game       |

Print the same summary from the terminal:

```bash
./my_hunter -h
```

```
My Hunter - a small Duck Hunt-like game.

Birds fly across the screen: aim at them and shoot to raise
your score, shown in the top-left corner.

Controls:
  Mouse         move the crosshair
  Left click    shoot
  Close window  quit the game
```

## How shooting works

When you hold the left mouse button, the game checks whether the crosshair is
over a bird's bounding box (see [`hunt_bird`](/reference/functions#hunt-bird)):

- **Hit:** the score increases, a "hit" marker appears where the bird was, and
  the bird respawns from the edge of the screen.
- **Miss:** the shot sound still plays, but the score is unchanged.

Both birds move and are tested on the same fixed timing tick, so shooting feels
consistent regardless of your frame rate. See
[The game loop](/architecture/game-loop) for the timing details.

/*
** EPITECH PROJECT, 2023
** my_hunter
** File description:
** Resource setup for the cursor/hit sprites (call2), sprite movement and
** the fixed-step frame timing driven by an sfClock.
*/

#include "my_hunter.h"

static void setup_cursor_sprite(hun_t *win)
{
    win->spt_cursor = sfSprite_create();
    sfSprite_setTexture(win->spt_cursor, win->txt_cursor, sfTrue);
    win->scl_cursor.x = 0.10;
    win->scl_cursor.y = 0.10;
    sfSprite_setScale(win->spt_cursor, win->scl_cursor);
}

static void setup_kill_sprite(hun_t *win)
{
    win->spt_kill = sfSprite_create();
    sfSprite_setTexture(win->spt_kill, win->txt_kill, sfTrue);
    win->rect_kill.width = 56;
    win->rect_kill.height = 30;
    sfSprite_setTextureRect(win->spt_kill, win->rect_kill);
    win->scl_kill.x = 2;
    win->scl_kill.y = 2;
    sfSprite_setScale(win->spt_kill, win->scl_kill);
}

int call2(hun_t *win)
{
    win->mario = load_music("assets/music.ogg");
    win->txt_cursor = load_texture("assets/crosshair.png");
    win->txt_kill = load_texture("assets/hit.png");
    if (win->mario == NULL || win->txt_cursor == NULL
        || win->txt_kill == NULL)
        return EXIT_ERROR;
    setup_cursor_sprite(win);
    setup_kill_sprite(win);
    return call3(win);
}

/* The small bird rises up the screen, respawning at the bottom once off-screen,
** and cycles through its 3-frame sprite sheet. */
void mv_bird1(hun_t *win)
{
    if (win->pos_bird1.y > -65)
        win->pos_bird1.y -= 20;
    else {
        win->pos_bird1.y = 442;
        win->pos_bird1.x = (rand() % (800 - 5 + 1)) + 5;
    }
    sfSprite_setPosition(win->spt_bird1, win->pos_bird1);
    if (win->rect_bird1.left == 130)
        win->rect_bird1.left = 0;
    else
        win->rect_bird1.left += 65;
    sfSprite_setTextureRect(win->spt_bird1, win->rect_bird1);
}

/* The duck flies left to right, respawning at the left once off-screen,
** and cycles through its 3-frame sprite sheet. */
void mv_bird(hun_t *win)
{
    if (win->pos_bird.x < 800)
        win->pos_bird.x += 20;
    else {
        win->pos_bird.x = -110;
        win->pos_bird.y = (rand() % (400 - 5 + 1)) + 5;
    }
    sfSprite_setPosition(win->spt_bird, win->pos_bird);
    if (win->rect_bird.left == 220)
        win->rect_bird.left = 0;
    else
        win->rect_bird.left += 110;
    sfSprite_setTextureRect(win->spt_bird, win->rect_bird);
}

/* Fixed animation step: advance the game roughly every 0.1s so movement and
** animation speed stay independent of the rendering frame rate. */
void clock1(hun_t *win)
{
    win->times = sfClock_getElapsedTime(win->clock);
    win->seconds = win->times.microseconds / 100000.0;
    if (win->seconds > 1.0) {
        hunt_bird(win);
        hunt_bird1(win);
        mv_bird(win);
        mv_bird1(win);
        sfClock_restart(win->clock);
    }
}

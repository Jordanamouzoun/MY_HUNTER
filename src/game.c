/*
** EPITECH PROJECT, 2023
** my_hunter
** File description:
** Gameplay: score formatting, remaining resource setup (call3) and the
** click-to-shoot collision logic for both birds.
*/

#include "my_hunter.h"

/*
** Write the decimal representation of a non-negative score into dst.
** dst must be at least 12 bytes long. The subject forbids sprintf, so the
** conversion is done by hand: digits are produced least-significant first
** in tmp, then copied back in the correct order and null-terminated.
*/
void score_to_str(int nb, char *dst)
{
    char tmp[16];
    int len = 0;
    int i = 0;

    if (nb <= 0) {
        dst[0] = '0';
        dst[1] = '\0';
        return;
    }
    while (nb > 0) {
        tmp[len] = '0' + (nb % 10);
        nb /= 10;
        len++;
    }
    for (i = 0; i < len; i++)
        dst[i] = tmp[len - 1 - i];
    dst[len] = '\0';
}

int call3(hun_t *win)
{
    win->str = malloc(16);
    win->score = sfText_create();
    win->record = load_font("assets/font.ttf");
    win->jump = sfSound_create();
    win->jomp = load_sound_buffer("assets/shot.ogg");
    if (win->str == NULL || win->record == NULL || win->jomp == NULL)
        return EXIT_ERROR;
    sfSound_setBuffer(win->jump, win->jomp);
    win->pos_kill.x = 1000;
    win->pos_kill.y = 1000;
    sfSprite_setPosition(win->spt_kill, win->pos_kill);
    return EXIT_OK;
}

void hunt_bird(hun_t *win)
{
    if (sfMouse_isButtonPressed(sfMouseLeft)) {
        sfSound_play(win->jump);
        if ((win->pos_mouse.x >= win->pos_bird.x - 110 &&
        win->pos_mouse.x <= win->pos_bird.x + 110) &&
        (win->pos_mouse.y >= win->pos_bird.y - 110 &&
        win->pos_mouse.y <= win->pos_bird.y + 110)) {
            win->pos_kill.x = win->pos_bird.x;
            win->pos_kill.y = win->pos_bird.y;
            sfSprite_setPosition(win->spt_kill, win->pos_kill);
            win->goal++;
            win->pos_bird.x = 900;
        }
    }
}

void hunt_bird1(hun_t *win)
{
    if ((win->pos_mouse.x >= win->pos_bird1.x - 60 &&
    win->pos_mouse.x <= win->pos_bird1.x + 60) &&
    (win->pos_mouse.y >= win->pos_bird1.y - 30 &&
    win->pos_mouse.y <= win->pos_bird1.y + 30)) {
        if (sfMouse_isButtonPressed(sfMouseLeft)) {
            win->pos_kill.x = win->pos_bird1.x;
            win->pos_kill.y = win->pos_bird1.y;
            sfSprite_setPosition(win->spt_kill, win->pos_kill);
            win->goal++;
            win->pos_bird1.y = -65;
        }
    }
}

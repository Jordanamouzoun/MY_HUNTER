/*
** EPITECH PROJECT, 2023
** my_hunter
** File description:
** Safe resource loading (with error reporting) and full teardown of the
** game state. Every loader returns NULL on failure after printing which
** asset could not be opened, so callers can abort cleanly with code 84.
*/

#include "my_hunter.h"

static void report_missing(char const *path)
{
    my_puterr("my_hunter: cannot open asset '");
    my_puterr(path);
    my_puterr("'\n");
}

sfTexture *load_texture(char const *path)
{
    sfTexture *texture = sfTexture_createFromFile(path, NULL);

    if (texture == NULL)
        report_missing(path);
    return texture;
}

sfFont *load_font(char const *path)
{
    sfFont *font = sfFont_createFromFile(path);

    if (font == NULL)
        report_missing(path);
    return font;
}

sfMusic *load_music(char const *path)
{
    sfMusic *music = sfMusic_createFromFile(path);

    if (music == NULL)
        report_missing(path);
    return music;
}

sfSoundBuffer *load_sound_buffer(char const *path)
{
    sfSoundBuffer *buffer = sfSoundBuffer_createFromFile(path);

    if (buffer == NULL)
        report_missing(path);
    return buffer;
}

/* Free the visual resources. All CSFML *_destroy calls are NULL-safe, so a
** partially built state (after a failed load) can still be torn down. */
static void destroy_visuals(hun_t *win)
{
    sfSprite_destroy(win->spt_ground);
    sfSprite_destroy(win->spt_bird);
    sfSprite_destroy(win->spt_bird1);
    sfSprite_destroy(win->spt_cursor);
    sfSprite_destroy(win->spt_kill);
    sfTexture_destroy(win->txt_ground);
    sfTexture_destroy(win->txt_bird);
    sfTexture_destroy(win->txt_bird1);
    sfTexture_destroy(win->txt_cursor);
    sfTexture_destroy(win->txt_kill);
    sfText_destroy(win->score);
    sfFont_destroy(win->record);
}

void destroy(hun_t *win)
{
    if (win == NULL)
        return;
    destroy_visuals(win);
    sfMusic_destroy(win->mario);
    sfSound_destroy(win->jump);
    sfSoundBuffer_destroy(win->jomp);
    sfRenderWindow_destroy(win->window);
    sfClock_destroy(win->clock);
    free(win->str);
    free(win);
}

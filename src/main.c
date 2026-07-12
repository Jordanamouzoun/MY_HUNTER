/*
** EPITECH PROJECT, 2023
** my_hunter
** File description:
** Program entry point, window and one-time setup, event handling,
** rendering and the main game loop.
*/

#include "my_hunter.h"

void even(hun_t *win)
{
    while (sfRenderWindow_pollEvent(win->window, &win->event)) {
        if (win->event.type == sfEvtClosed)
            sfRenderWindow_close(win->window);
    }
}

/* Settings that only need to be applied once, after every resource exists. */
static void setup_window(hun_t *win)
{
    sfRenderWindow_setFramerateLimit(win->window, FRAMERATE);
    sfRenderWindow_setMouseCursorVisible(win->window, sfFalse);
    sfText_setFont(win->score, win->record);
    sfMusic_setLoop(win->mario, sfTrue);
    sfMusic_play(win->mario);
}

/* Create the background and bird sprites and bind them to their textures. */
static void bind_birds(hun_t *win)
{
    win->spt_ground = sfSprite_create();
    win->spt_bird = sfSprite_create();
    win->spt_bird1 = sfSprite_create();
    sfSprite_setScale(win->spt_bird, win->scl_bird);
    sfSprite_setScale(win->spt_bird1, win->scl_bird1);
    sfSprite_setTexture(win->spt_ground, win->txt_ground, sfTrue);
    sfSprite_setTexture(win->spt_bird, win->txt_bird, sfTrue);
    sfSprite_setTexture(win->spt_bird1, win->txt_bird1, sfTrue);
    sfSprite_setTextureRect(win->spt_ground, win->rect_grd);
    sfSprite_setTextureRect(win->spt_bird, win->rect_bird);
    sfSprite_setTextureRect(win->spt_bird1, win->rect_bird1);
}

int call1(hun_t *win)
{
    if (call2(win) != EXIT_OK)
        return EXIT_ERROR;
    win->scl_bird1.x = 2.2;
    win->scl_bird1.y = 2.2;
    win->clock = sfClock_create();
    win->txt_ground = load_texture("assets/background.png");
    win->txt_bird = load_texture("assets/duck.png");
    win->txt_bird1 = load_texture("assets/bird.png");
    if (win->txt_ground == NULL || win->txt_bird == NULL
        || win->txt_bird1 == NULL)
        return EXIT_ERROR;
    bind_birds(win);
    win->window = sfRenderWindow_create(win->video_mode, WIN_TITLE,
        sfClose | sfResize, NULL);
    if (win->window == NULL)
        return EXIT_ERROR;
    setup_window(win);
    return EXIT_OK;
}

int call(hun_t *win)
{
    srand(time(NULL));
    win->scl_bird.x = 0.75;
    win->scl_bird.y = 0.75;
    win->video_mode.width = WIN_WIDTH;
    win->video_mode.height = WIN_HEIGHT;
    win->video_mode.bitsPerPixel = 32;
    win->rect_grd.width = WIN_WIDTH;
    win->rect_grd.height = WIN_HEIGHT;
    win->rect_bird.width = 110;
    win->rect_bird.height = 110;
    win->rect_bird1.width = 60;
    win->rect_bird1.height = 30;
    return call1(win);
}

void display(hun_t *win)
{
    score_to_str(win->goal, win->str);
    sfText_setString(win->score, win->str);
    win->pos_mouse = sfMouse_getPositionRenderWindow(win->window);
    win->pos_cursor.x = win->pos_mouse.x;
    win->pos_cursor.y = win->pos_mouse.y;
    sfSprite_setPosition(win->spt_cursor, win->pos_cursor);
    clock1(win);
    sfRenderWindow_clear(win->window, sfBlue);
    sfRenderWindow_drawSprite(win->window, win->spt_ground, NULL);
    sfRenderWindow_drawSprite(win->window, win->spt_bird, NULL);
    sfRenderWindow_drawSprite(win->window, win->spt_cursor, NULL);
    sfRenderWindow_drawSprite(win->window, win->spt_bird1, NULL);
    sfRenderWindow_drawSprite(win->window, win->spt_kill, NULL);
    sfRenderWindow_drawText(win->window, win->score, NULL);
    sfRenderWindow_display(win->window);
}

static int is_help(char const *arg)
{
    return arg[0] == '-' && arg[1] == 'h' && arg[2] == '\0';
}

static int run_game(void)
{
    hun_t *win = calloc(1, sizeof(hun_t));

    if (win == NULL) {
        my_puterr("my_hunter: memory allocation failed\n");
        return EXIT_ERROR;
    }
    if (call(win) != EXIT_OK) {
        destroy(win);
        return EXIT_ERROR;
    }
    while (sfRenderWindow_isOpen(win->window)) {
        even(win);
        display(win);
    }
    destroy(win);
    return EXIT_OK;
}

int main(int argc, char **argv)
{
    if (argc == 2 && is_help(argv[1])) {
        describ();
        return EXIT_OK;
    }
    if (argc != 1) {
        my_puterr("my_hunter: usage: ./my_hunter [-h]\n");
        return EXIT_ERROR;
    }
    return run_game();
}

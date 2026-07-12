/*
** EPITECH PROJECT, 2023
** my_hunter
** File description:
** Public interface of the my_hunter game: game state and function prototypes.
*/

#ifndef MY_HUNTER_H
    #define MY_HUNTER_H

    #include <SFML/Graphics.h>
    #include <SFML/Audio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <time.h>

    /* Window and timing configuration. */
    #define WIN_WIDTH   800
    #define WIN_HEIGHT  600
    #define WIN_TITLE   "My Hunter"
    #define FRAMERATE   60

    /* Process exit codes, as required by the project subject. */
    #define EXIT_OK     0
    #define EXIT_ERROR  84

/*
** hun_t holds the whole game state: the window, the timing clock, every
** SFML resource (textures, sprites, sounds, font) and the geometric data
** (positions, scales, texture rectangles) used to render and animate them.
** A single instance is allocated (zero-initialised) and threaded through
** every function so no global state is needed.
*/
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

    /* Textures */
    sfTexture *txt_ground;
    sfTexture *txt_bird;
    sfTexture *txt_bird1;
    sfTexture *txt_cursor;
    sfTexture *txt_kill;

    /* Sprites */
    sfSprite *spt_ground;
    sfSprite *spt_bird;
    sfSprite *spt_bird1;
    sfSprite *spt_cursor;
    sfSprite *spt_kill;

    /* Texture rectangles (current sprite-sheet frames) */
    sfIntRect rect_grd;
    sfIntRect rect_bird;
    sfIntRect rect_bird1;
    sfIntRect rect_kill;

    /* Positions and scales */
    sfVector2i pos_mouse;
    sfVector2f pos_bird;
    sfVector2f scl_bird;
    sfVector2f pos_bird1;
    sfVector2f scl_bird1;
    sfVector2f pos_cursor;
    sfVector2f scl_cursor;
    sfVector2f pos_kill;
    sfVector2f scl_kill;
} hun_t;

/* main.c -- window setup, event handling, rendering and the game loop */
int call(hun_t *win);
int call1(hun_t *win);
void even(hun_t *win);
void display(hun_t *win);

/* update.c -- resource setup (call2), sprite movement and frame timing */
int call2(hun_t *win);
void mv_bird(hun_t *win);
void mv_bird1(hun_t *win);
void clock1(hun_t *win);

/* game.c -- gameplay: score formatting, shooting and remaining setup */
int call3(hun_t *win);
void score_to_str(int nb, char *dst);
void hunt_bird(hun_t *win);
void hunt_bird1(hun_t *win);

/* resources.c -- safe resource loading and full teardown */
sfTexture *load_texture(char const *path);
sfFont *load_font(char const *path);
sfMusic *load_music(char const *path);
sfSoundBuffer *load_sound_buffer(char const *path);
void destroy(hun_t *win);

/* help.c -- the -h screen and low-level string output helpers */
int my_putstr(char const *str);
void my_puterr(char const *str);
void describ(void);

#endif /* MY_HUNTER_H */

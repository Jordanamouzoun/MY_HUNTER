# Resource management

Every image, sound, font and the window are **heap-allocated by CSFML** and must
be explicitly freed. My Hunter centralises loading and freeing in
[`src/resources.c`](/reference/modules#resources-c) so nothing leaks and a
missing file never crashes the game.

## Safe loading

Instead of calling `sfTexture_createFromFile` directly, the setup code uses thin
wrappers that report failures:

```c
sfTexture *load_texture(char const *path)
{
    sfTexture *texture = sfTexture_createFromFile(path, NULL);

    if (texture == NULL)
        report_missing(path);   // "my_hunter: cannot open asset '<path>'\n"
    return texture;
}
```

There is one loader per resource type: `load_texture`, `load_font`,
`load_music`, `load_sound_buffer`. Each returns `NULL` on failure after printing
which asset is missing to **stderr**.

## Failing cleanly (exit code 84)

The setup functions check the pointers they just loaded and **propagate** an
error upward instead of using half-loaded resources:

```c
int call2(hun_t *win)
{
    win->mario = load_music("assets/music.ogg");
    win->txt_cursor = load_texture("assets/crosshair.png");
    win->txt_kill = load_texture("assets/hit.png");
    if (win->mario == NULL || win->txt_cursor == NULL
        || win->txt_kill == NULL)
        return EXIT_ERROR;          // 84
    ...
    return call3(win);
}
```

`call3 → call2 → call1 → call → run_game` all forward the failure, so a missing
asset ends with a clear message and exit code `84` — never a `NULL`
dereference or a crash. This is what makes the game robust against *"a missing
texture / font / sound"*.

## Zero-initialised state

The state is created with `calloc`, so every pointer starts as `NULL`:

```c
hun_t *win = calloc(1, sizeof(hun_t));
if (win == NULL) {
    my_puterr("my_hunter: memory allocation failed\n");
    return EXIT_ERROR;
}
```

This matters for two reasons:

1. Fields that are read before being set (like a bird's start position) hold a
   defined value instead of garbage.
2. Teardown can safely run on a **partially built** state (see below).

## Teardown

`destroy()` frees everything and can be called at any point — including the
setup error path — because every CSFML `*_destroy` is a no-op on `NULL`:

```c
void destroy(hun_t *win)
{
    if (win == NULL)
        return;
    destroy_visuals(win);            // sprites, textures, text, font
    sfMusic_destroy(win->mario);
    sfSound_destroy(win->jump);
    sfSoundBuffer_destroy(win->jomp);
    sfRenderWindow_destroy(win->window);
    sfClock_destroy(win->clock);
    free(win->str);                  // the score buffer
    free(win);                       // the state itself
}
```

Because the state is zero-initialised and `*_destroy` tolerates `NULL`, a
failure that happens after loading only *three* textures still frees exactly
those three and skips the rest.

## Verified leak-free

Running the game under **AddressSanitizer** reports **no leaks and no invalid
accesses** originating from the game's own code. The only allocations still
outstanding at exit come from inside the graphics/audio driver libraries, which
are outside the program's control.

/*
** EPITECH PROJECT, 2023
** my_hunter
** File description:
** The -h help screen and the low-level string output helpers used across
** the project (stdout for normal output, stderr for errors).
*/

#include "my_hunter.h"

static void my_putchar(char c)
{
    write(1, &c, 1);
}

int my_putstr(char const *str)
{
    int i = 0;

    for (i = 0; str[i] != '\0'; i++)
        my_putchar(str[i]);
    return i;
}

void my_puterr(char const *str)
{
    int len = 0;

    while (str[len] != '\0')
        len++;
    write(2, str, len);
}

void describ(void)
{
    my_putstr("My Hunter - a small Duck Hunt-like game.\n\n");
    my_putstr("Birds fly across the screen: aim at them and shoot to raise\n");
    my_putstr("your score, shown in the top-left corner.\n\n");
    my_putstr("Controls:\n");
    my_putstr("  Mouse         move the crosshair\n");
    my_putstr("  Left click    shoot\n");
    my_putstr("  Close window  quit the game\n");
}

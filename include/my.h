/*
** EPITECH PROJECT, 2020
** 0
** File description:
** 0
*/

#include <SFML/Graphics.h>
#include <SFML/Audio.h>
#include <SFML/Window.h>
#include <SFML/System.h>

#include <unistd.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct map_s
{
    sfVector2f **map;
    int x;
    int y;
} map_t;

typedef struct object_s {
    sfSprite *sprite;
    sfTexture *texture;
    sfIntRect rect;
} object_t;

typedef struct game_s {
    sfRenderWindow *window;
    object_t background;
    object_t character;
    sfClock *clock;
    sfEvent event;
    int **int_map;
    object_t blue_buttons;
    object_t green_buttons;
    object_t yellow_buttons;
    object_t blue_buttons_click;
    object_t green_buttons_click;
    object_t yellow_buttons_click;
    sfVector2f **map;
} game_t;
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

#include <SFML/System/Vector2.h>
#include <SFML/System/Export.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>

#include <math.h>

#include <stdio.h>

#include <stdlib.h>
#include <string.h>


typedef struct map_s
{
    int **map;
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
} game_t;
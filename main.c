/*
** EPITECH PROJECT, 2020
** 0
** File description:
** 0
*/

#include "my.h"

#define MAP_X 5
#define MAP_Y 5
#define ANGLE_X 45
#define ANGLE_Y 35

sfVector2f project_iso_point(int x, int y, int z)
{
    sfVector2f two_dpoint;

    two_dpoint.x = cos(ANGLE_X) * x - cos(ANGLE_X) * y;
    two_dpoint.y = cos(ANGLE_Y) * y + sin(ANGLE_Y) * z;

    return two_dpoint;
}

sfVector2f **create_2d_map(int **threedmap)
{
    sfVector2f **twod_map = malloc(sizeof(sfVector2f *) * MAP_X + 1);

    for (int i = 0; i < MAP_X; i++)
        twod_map[i] = malloc(sizeof(sfVector2f) * MAP_Y + 1);

    for (int y = 0; y < MAP_Y; y++)
        for (int x = 0; x != MAP_X; x++)
            twod_map[y][x] = project_iso_point(x, y, threedmap[x][y]);

    return twod_map;
}

void view_map(map_t *map)
{
    for (int i = 0; i != MAP_Y; i++)
    {
        for (int j = 0; j != MAP_X; j++)
        {
            printf("map[%d][%d] = %d\n", i, j, map->map[i][j]);
        }
    }
    printf("\n");
}

sfVertexArray *create_line(sfVector2f point1, sfVector2f point2)
{
    sfVertexArray *vertex_array = sfVertexArray_create();
    sfVertex vertex1 = {.position = point1, .color = sfWhite};
    sfVertex vertex2 = {.position = point2, .color = sfWhite};
    sfVertexArray_append(vertex_array, vertex1);
    sfVertexArray_append(vertex_array, vertex2);
    sfVertexArray_setPrimitiveType(vertex_array, sfLinesStrip);
    return (vertex_array);
}

int draw_2d_map(sfRenderWindow *window, sfVector2f **twod_map)
{
    for (int i = 0; i < MAP_Y; i++) {
        for (int j = 0; j < MAP_X; j++) {
            create_line(twod_map[i][j], twod_map[i][j + 1]);
            create_line(twod_map[i][j], twod_map[i + 1][j]);
            //create_line(twod_map[i][j], twod_map[i + 1][j]);
        }
    }
}

sfRenderWindow *create_window(char *windowname)
{
    sfVideoMode mode = {1920, 1080, 32};
    sfRenderWindow *window = sfRenderWindow_create(mode, windowname, sfResize | sfClose, NULL);

    sfRenderWindow_setVerticalSyncEnabled(window, sfTrue);
    return window;
}

void poll_event(game_t *game, sfEvent event)
{
    while (sfRenderWindow_pollEvent(game->window, &event))
    {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(game->window);
    }
}

void draw_map(game_t *game, sfVector2f **twod_map)
{
    draw_2d_map(game->window, twod_map);
}

void game_loop(game_t *game, sfVector2f **twod_map)
{
    while (sfRenderWindow_isOpen(game->window))
    {
        sfRenderWindow_clear(game->window, sfBlack);
        poll_event(game, game->event);
        draw_map(game, twod_map);
        sfRenderWindow_display(game->window);
    }
}

void init_map(map_t *map)
{
    int **base_map = malloc(sizeof(int *) * MAP_X);
    for (int i = 0; i < MAP_X; i++)
        base_map[i] = malloc(sizeof(int) * MAP_Y);

    for (int i = 0; i < MAP_Y; i++)
    {
        for (int j = 0; j < MAP_X; j++)
        {
            base_map[i][j] = 0;
        }

    }
    map->map = base_map;
}

void game()
{
    game_t game;
    map_t map;
    init_map(&map);
    view_map(&map);
    map.map[2][1] = 5;
    view_map(&map);

    game.window = create_window("My_World");
    sfVector2f **twod_map = create_2d_map(map.map);
    game_loop(&game, twod_map);
}

int main(int argc, char const *argv[])
{
    game();
    return 0;
}

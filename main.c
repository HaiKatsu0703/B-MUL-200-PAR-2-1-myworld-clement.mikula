/*
** EPITECH PROJECT, 2020
** 0
** File description:
** 0
*/

#include "my.h"

#define MAP_X 13
#define MAP_Y 13
#define ANGLE_X 45 // 45
#define ANGLE_Y 35 // 35

#define TRANS_X 960
#define TRANS_Y 50

void move_vertex_up(game_t *game)
{
    for (int i = 0; i < MAP_X; i++)
    {

        for (int j = 0; j < MAP_Y; j++)
        {
            if (sfMouse_getPositionRenderWindow(game->window).x < (game->map[i][j].x + TRANS_X + 20) && sfMouse_getPositionRenderWindow(game->window).x > (game->map[i][j].x + TRANS_X - 20) && sfMouse_getPositionRenderWindow(game->window).y < (game->map[i][j].y + TRANS_Y + 20) && sfMouse_getPositionRenderWindow(game->window).y > (game->map[i][j].y + TRANS_Y - 20))
            {
                printf("tu clique\n");
                game->int_map[i][j] += 10;
            }
        }
    }
    sfClock_restart(game->clock);
}

void move_tiles_up(game_t *game)
{
    for (int i = 0; i < MAP_X - 1; i++)
    {
        for (int j = 0; j < MAP_Y - 1; j++)
        {
            if (sfMouse_getPositionRenderWindow(game->window).x < (game->map[i][j].x + TRANS_X + 20) && sfMouse_getPositionRenderWindow(game->window).x > (game->map[i][j].x + TRANS_X - 20) && sfMouse_getPositionRenderWindow(game->window).y < (game->map[i][j].y + TRANS_Y + 20) && sfMouse_getPositionRenderWindow(game->window).y > (game->map[i][j].y + TRANS_Y - 20))
            {
                game->int_map[i][j] += 10;
                game->int_map[i + 1][j] += 10;
                game->int_map[i][j + 1] += 10;
                game->int_map[i + 1][j + 1] += 10;
            }
        }
    }
    sfClock_restart(game->clock);
}
void move_vertex_down(game_t *game)
{
    for (int i = 0; i < MAP_X; i++)
    {
        for (int j = 0; j < MAP_Y; j++)
        {
            if (sfMouse_getPositionRenderWindow(game->window).x < (game->map[i][j].x + TRANS_X + 100) && sfMouse_getPositionRenderWindow(game->window).x > (game->map[i][j].x + TRANS_X - 100) && sfMouse_getPositionRenderWindow(game->window).y < (game->map[i][j].y + TRANS_Y + 100) && sfMouse_getPositionRenderWindow(game->window).y > (game->map[i][j].y + TRANS_Y - 100))
            {
                if (game->int_map[i][j] > 10)
                    game->int_map[i][j] -= 5;
                if (game->int_map[i][j] > 0)
                    game->int_map[i][j] -= 1;

                else if (game->int_map[i][j] < -10)
                    game->int_map[i][j] += 5;
                else if (game->int_map[i][j] < 0)
                    game->int_map[i][j] += 1;
            }
        }
    }
    sfClock_restart(game->clock);
}

//
sfVertexArray *create_line(sfVector2f point1, sfVector2f point2, int x_dec, int y_dec)
{
    sfVertexArray *vertex_array = sfVertexArray_create();
    sfVertex vertex1 = {.position = point1, .color = sfWhite};
    sfVertex vertex2 = {.position = point2, .color = sfWhite};

    vertex1.position.x += x_dec;
    vertex1.position.y += y_dec;
    vertex2.position.x += x_dec;
    vertex2.position.y += y_dec;
    sfVertexArray_append(vertex_array, vertex1);
    sfVertexArray_append(vertex_array, vertex2);
    sfVertexArray_setPrimitiveType(vertex_array, sfLinesStrip);
    return (vertex_array);
}
//

//
void draw_2d_map(sfRenderWindow *window, sfVector2f **d2_map, int x_dec, int y_dec)
{
    sfRenderWindow_clear(window, sfBlack);
    for (int y = 0; y < MAP_Y - 1; y++)
    {
        for (int x = 0; x < MAP_X - 1; x++)
        {
            sfRenderWindow_drawVertexArray(window, create_line(d2_map[y][x], d2_map[y][x + 1], x_dec, y_dec), NULL);
            sfRenderWindow_drawVertexArray(window, create_line(d2_map[y][x], d2_map[y + 1][x], x_dec, y_dec), NULL);
        }
        sfRenderWindow_drawVertexArray(window, create_line(d2_map[y][MAP_X - 1], d2_map[y + 1][MAP_X - 1], x_dec, y_dec), NULL);
    }
    for (int x = 0; x < MAP_X - 1; x++)
        sfRenderWindow_drawVertexArray(window, create_line(d2_map[MAP_Y - 1][x], d2_map[MAP_Y - 1][x + 1], x_dec, y_dec), NULL);
}
//

//
int **create_map(void)
{
    int **map = malloc(MAP_Y * sizeof(int *));

    for (int i = 0; i < MAP_Y; i++)
        map[i] = calloc(MAP_X, sizeof(int));
    return map;
}
//

sfRenderWindow *create_window(char *windowname)
{
    sfVideoMode mode = {1920, 1080, 32};
    sfRenderWindow *window = sfRenderWindow_create(mode, windowname, sfResize | sfClose, NULL);

    sfRenderWindow_setVerticalSyncEnabled(window, sfTrue);
    return window;
}

//
sfVector2f project_iso_point(int x, int y, int z)
{
    sfVector2f d2_point;

    d2_point.x = cos(ANGLE_X * M_PI / 180) * x - cos(ANGLE_X * M_PI / 180) * y;
    d2_point.y = sin(ANGLE_Y * M_PI / 180) * y + sin(ANGLE_Y * M_PI / 180) * x - z;
    return d2_point;
}
//

//
sfVector2f **create_2d_map(int **map)
{
    sfVector2f **d2_map = malloc((MAP_Y + 1) * sizeof(sfVector2f *));

    for (int i = 0; i < MAP_Y + 1; i++)
        d2_map[i] = malloc(MAP_X * sizeof(sfVector2f));
    for (int y = 0; y < MAP_Y; y++)
        for (int x = 0; x < MAP_X; x++)
        {
            d2_map[y][x] = project_iso_point(x * 64, y * 64, map[y][x]);
        }
    return d2_map;
}
//

void game_loop(game_t *game)
{
    game->clock = sfClock_create();
    sfTime time;
    float seconds = 0;

    game->window = create_window("my world");
    game->int_map = create_map();

    while (sfRenderWindow_isOpen(game->window))
    {
        sfRenderWindow_clear(game->window, sfBlack);

        game->map = create_2d_map(game->int_map);
        draw_2d_map(game->window, game->map, TRANS_X, TRANS_Y);

        while (sfRenderWindow_pollEvent(game->window, &game->event))
            if (game->event.type == sfEvtClosed)
                sfRenderWindow_close(game->window);

        if (seconds > 0.016)
        {
            if (sfMouse_isButtonPressed(sfMouseRight))
                move_vertex_down(game);
            if (sfMouse_isButtonPressed(sfMouseLeft))
                move_vertex_up(game);
            if (sfKeyboard_isKeyPressed(sfKeyT))
                move_tiles_up(game);
        }
        time = sfClock_getElapsedTime(game->clock);
        seconds = time.microseconds / 1000000.0;

        sfRenderWindow_display(game->window);
        for (int i = 0; i < MAP_Y; i++)
            free(game->map[i]);
        free(game->map);
    }
}

void game_help(int argc, char **argv)
{
    if (argc == 2 && argv[1][0] == '-' && argv[1][1] == 'h')
        write(1, "HOW TO PLAY\n", 13);
}

int main(int argc, char **argv)
{
    game_help(argc, argv);
    game_t game;
    game_loop(&game);

    return 0;
}

/*
** EPITECH PROJECT, 2020
** 0
** File description:
** 0
*/

#include "my.h"

void create_sprite(object_t *object, char *filepath, sfVector2f scale)
{
    object->sprite = sfSprite_create();
    object->texture = sfTexture_createFromFile(filepath, NULL);
    sfSprite_setTexture(object->sprite, object->texture, sfTrue);
    sfSprite_setScale(object->sprite, scale);
}

void click_sprite(sfEvent event, game_t *game)
{
    if (event.type == sfEvtMouseButtonPressed) {
        sfVector2f spritepos = sfSprite_getPosition(game->buttons.sprite);
        sfVector2i mouse = sfMouse_getPositionRenderWindow(game->window);
        if (mouse.x >= spritepos.x && mouse.x <= spritepos.x + 220 &&
         mouse.y >= spritepos.y && mouse.y <= spritepos.y + 220)
            sfSprite_move(game->buttons.sprite, (sfVector2f){0, -1000});
    }
}
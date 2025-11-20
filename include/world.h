#ifndef WORLD_H
#define WORLD_H

#include "game.h"

void display_map(Game *game);
void move_player(Game *game, char direction);
void generate_random_encounter(Game *game);
void update_map_progressoin(Game *game);
void update_game_state(Game *game);

#endif
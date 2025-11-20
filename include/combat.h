#ifndef COMBAT_H
#define COMBAT_H

#include "game.h"

void handle_combat(Game *game, int npc_index);
void use_special_ability(Character *player, NPC *npc);
void display_combat_menu(Character *player);

#endif
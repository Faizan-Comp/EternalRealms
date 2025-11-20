#ifndef QUEST_SYSTEM_H
#define QUEST_SYSTEM_H

#include "game.h"

void initialize_quests(Game *game);
void update_quest_progress(Game *game, int quest_id, int progress);
void display_quest_log(Game *game);

#endif
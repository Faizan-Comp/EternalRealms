#ifndef AI_DIALOGUE_H
#define AI_DIALOGUE_H

#include "game.h"

void handle_dialogue(Game *game);
void generate_dialogue_tree(NPC *npc);
int calculate_ai_response(NPC *npc, int player_choice, int player_morality);
void generate_dynamic_response(NPC *npc, Character *player, int choice_made);
void handle_ai_dialogue(Game *game);
void handle_traditional_dialogue(Game *game);
void initialize_gemma3npc();

#endif
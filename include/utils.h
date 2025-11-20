#ifndef UTILS_H
#define UTILS_H

#include "game.h"

int calculate_damage(int attacker_strength, int defender_defense);
int calculate_experience_gain(int enemy_level, int enemy_strength);
void level_up_character(Character *player);
int check_level_up(Character *player);
void clear_input_buffer();
void press_enter_to_continue();
char* get_player_class_name(PlayerClass player_class);
char* get_morality_description(int morality);
void save_conversation_history(const char* npc_name, const char* player_input, const char* npc_response);
char* load_conversation_history(const char* npc_name);

#endif

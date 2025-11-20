#ifndef LLAMA_INTEGRATION_H
#define LLAMA_INTEGRATION_H

#include "game.h"

int init_ai_model(const char* model_path);
void free_ai_model();
AI_Response generate_ai_response(const char* npc_name, const char* npc_personality, const char* npc_backstory, int npc_morality, const char* player_input, const char* conversation_history, int player_morality, const char* player_class);

#endif
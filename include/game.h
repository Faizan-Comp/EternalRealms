#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 50
#define MAX_DIALOGUE_LENGTH 500
#define MAX_CHOICES 4
#define MAX_INVENTORY 20
#define MAX_NPCS 10
#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_QUESTS 10

typedef enum {
    WARRIOR,
    MAGE,
    ROGUE,
    CLERIC
} PlayerClass;

typedef enum {
    HEALTH_POTION,
    MANA_POTION,
    STRENGTH_POTION,
    DEFENSE_POTION,
    KEY_ITEM
} ItemType;

typedef enum {
    PEACEFUL,
    COMBAT,
    DIALOGUE,
    GAME_OVER,
    VICTORY
} GameState;

typedef enum {
    ENDING_PEACE,
    ENDING_CONQUEST,
    ENDING_SACRIFICE,
    ENDING_BETRAYAL,
    ENDING_BALANCE,
    TOTAL_ENDINGS
} EndingType;

struct Item {
    char name[MAX_NAME_LENGTH];
    ItemType type;
    int value;
    int quantity;
};

struct Character {
    char name[MAX_NAME_LENGTH];
    int health;
    int max_health;
    int mana;
    int max_mana;
    int strength;
    int defense;
    int agility;
    int intelligence;
    int level;
    int experience;
    PlayerClass player_class;
    struct Item inventory[MAX_INVENTORY];
    int inventory_count;
    int gold;
};

struct DialogueNode {
    char question[MAX_DIALOGUE_LENGTH];
    char choices[MAX_CHOICES][MAX_DIALOGUE_LENGTH];
    int choice_points[MAX_CHOICES];
    int morality_shift[MAX_CHOICES];
    int next_dialogue[MAX_CHOICES];
};

struct NPC {
    char name[MAX_NAME_LENGTH];
    int health;
    int max_health;
    int strength;
    int defense;
    struct DialogueNode *dialogue_tree;
    int current_dialogue;
    int is_hostile;
    int morality;
    char personality[200];
    char backstory[500];
    int use_ai_dialogue;
};

struct Quest {
    char title[MAX_NAME_LENGTH];
    char description[MAX_DIALOGUE_LENGTH];
    int required_item;
    int required_kills;
    int reward_gold;
    int reward_exp;
    int completed;
    int active;
};

struct Game {
    struct Character player;
    struct NPC npcs[MAX_NPCS];
    int npc_count;
    char map[MAP_HEIGHT][MAP_WIDTH];
    int player_x, player_y;
    GameState state;
    int current_npc;
    int game_progress;
    int morality;
    EndingType ending;
    struct Quest quest_log[MAX_QUESTS];
    int current_quest_count;
};

typedef struct Item Item;
typedef struct Character Character;
typedef struct DialogueNode DialogueNode;
typedef struct NPC NPC;
typedef struct Quest Quest;
typedef struct Game Game;

typedef struct {
    char response[2000];
    int morality_shift;
    int relationship_change;
    char next_question[MAX_DIALOGUE_LENGTH];
} AI_Response;

int init_ai_model(const char* model_path);
void free_ai_model();
AI_Response generate_ai_response(const char* npc_name, const char* npc_personality, const char* npc_backstory, int npc_morality, const char* player_input, const char* conversation_history, int player_morality, const char* player_class);

void initialize_game(Game *game);
void character_creation(Character *player);
void display_stats(Character *player);
void display_map(Game *game);
void move_player(Game *game, char direction);
void handle_combat(Game *game, int npc_index);
void handle_dialogue(Game *game);
void update_game_state(Game *game);
void save_game(Game* game);
void load_game(Game *game);
void display_inventory(Character *player);
void use_item(Character *player, int item_index);
void initialize_quests(Game *game);
void update_quest_progress(Game *game, int quest_id, int progress);
void display_quest_log(Game *game);
void use_special_ability(Character *player, NPC *npc);
void generate_random_encounter(Game *game);
void update_map_progression(Game *game);

int calculate_damage(int attacker_strengtgh, int defender_defense);
int calculate_experience_gain(int enemy_level, int enemy_strength);
void level_up_character(Character *player);
int check_level_up(Character *player);
void clear_input_buffer();
void press_enter_to_continue();

void handle_ai_dialogue(Game *game);
void handle_traditional_dialogue(Game *game);
void generate_dialogue_tree(NPC *npc);
char* get_player_class_name(PlayerClass player_class);
char* get_morality_description(int morality);
void save_conversation_history(const char* npc_name, const char* player_input, const char* npc_response);
char* load_conversation_history(const char* npc_name);

#endif
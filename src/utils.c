#include "game.h"
#include <string.h>

int calculate_damage(int attacker_strength, int defender_defense) {
    int base_damage = attacker_strength + (rand() % 6);
    int damage = base_damage - (defender_defense / 2);
    return damage > 0 ? damage: 1;
}

int calculate_experience_gain(int enemy_level, int enemy_strength) {
    return (enemy_level) * 10 + (enemy_strength * 2);
}

void level_up_character(Character *player) {
    player->level++;
    player->max_health += 10 + (player->player_class == WARRIOR ? 5 : 0);
    player->max_mana += 5 + (player->player_class == MAGE ? 10 : 0);
    player->strength += 2 + (player->player_class == WARRIOR ? 3 : 0);
    player->defense += 2;
    player->agility += 2 + (player->player_class == ROGUE ? 3 : 0);
    player->intelligence += 2 + (player->player_class == MAGE ? 3 : 0);

    player->health = player->max_health;
    player->mana = player->max_mana;

    printf("\n=== LEVEL UP! ===\n");
    printf("You are now level %d!\n", player->level);
    printf("Health: %d -> %d\n", player->max_health - 10, player->max_health);
    printf("Mana: %d -> %d\n", player->max_mana - 5, player->max_mana);
    printf("Strength: +%d\n", 2 + (player->player_class == WARRIOR ? 3 : 0));
    printf("Defense: +2\n");
    printf("Agility: +%d\n", 2 + (player->player_class == ROGUE ? 3 : 0));
    printf("Intelligence: +%d\n", 2 + (player->player_class == MAGE ? 3 : 0));
}

int check_level_up(Character *player) {
    int exp_needed = player->level * 100;
    if (player->experience >= exp_needed) {
        player->experience -= exp_needed;
        level_up_character(player);
        return 1;
    }
    return 0;
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void press_enter_to_continue() {
    printf("Press Enter to continue...");
    clear_input_buffer();
    getchar();
}

char* get_player_class_name(PlayerClass player_class) {
    switch(player_class) {
        case WARRIOR: return "Warrior";
        case MAGE: return "Mage";
        case ROGUE: return "Rogue";
        case CLERIC: return "Cleric";
        default: return "Adventurer";
    }
}

char* get_morality_description(int morality) {
    if (morality >= 80) return "Saintly Good";
    if (morality >= 60) return "Very Good";
    if (morality >= 40) return "Good";
    if (morality >= 20) return "Somewhat Good";
    if (morality >= -20) return "Neutral";
    if (morality >= -40) return "Somewhat Evil";
    if (morality >= -60) return "Evil";
    return "Very Evil";
}

void save_conversation_history(const char* npc_name, const char* player_input, const char* npc_response) {
    char filename[100];
    snprintf(filename, sizeof(filename), "data/conversation_%s.txt", npc_name);

    FILE *file = fopen(filename, "a");
    if (file) {
        fprintf(file, "Player: %s\n", player_input);
        fprintf(file, "%s: %s\n\n", npc_name, npc_response);
        fclose(file);
    }
}

char* load_conversation_history(const char* npc_name) {
    static char history[5000] = "";
    char filename[100];
    snprintf(filename, sizeof(filename), "data/conversation_%s.txt", npc_name);

    FILE *file = fopen(filename, "r");
    if (file) {
        history[0] = '\0';
        char line[256];
        int line_count = 0;

        while (fgets(line, sizeof(line), file)) {
            if (line_count >= 20) {
                char *first_newline = strchr(history, '\n');
                if (first_newline) {
                    memmove(history, first_newline + 1, strlen(first_newline + 1) + 1);
                }
            } else {
                line_count++;
            }
            strcat(history, line);
        }
        fclose(file);
    } else {
        strcpy(history, "No previoius conversation.");
    }

    return history;
}
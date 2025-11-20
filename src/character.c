#include "game.h"

void initialize_game(Game *game) {
    printf("=== Eternal Realms RPG ===\n");

    if (!init_ai_model("models/LFM2-8B-A1B-Q6_K.gguf")) {
        printf("WARNING: Using fallback AI mode.\n");
        printf("Press Enter to continue..");
        getchar();
    }

    character_creation(&game->player);

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) {
                game->map[y][x] = '#';
            } else {
                game->map[y][x] = '.';
            }

        }
    }

    game->map[2][2] = 'T';
    game->map[5][10] = '~';
    game->map[8][15] = 'C';
    game->map[3][8] = 'N';
    game->map[7][5] = 'E';
    game->map[4][12] = 'A';

    game->player_x = 1;
    game->player_y = 1;
    game->map[game->player_y][game->player_x] = 'P';

    game->npc_count = 3;

    strcpy(game->npcs[0].name, "Elder Wisdom");
    game->npcs[0].health = 100;
    game->npcs[0].max_health = 100;
    game->npcs[0].strength = 5;
    game->npcs[0].defense = 5;
    game->npcs[0].is_hostile = 0;
    game->npcs[0].morality = 80;
    game->npcs[0].use_ai_dialogue = 1;
    strcpy(game->npcs[0].personality, "wise, compassionate, patient, believes in balance");
    strcpy(game->npcs[0].backstory, "A centuries-old sage who guides heroes. Believes true power comes from wisdom");
    generate_dialogue_tree(&game->npcs[0]);

    strcpy(game->npcs[1].name, "Dark Knight Malakor");
    game->npcs[1].health = 80;
    game->npcs[1].max_health = 80;
    game->npcs[1].strength = 15;
    game->npcs[1].defense = 12;
    game->npcs[1].is_hostile = 1;
    game->npcs[1].morality = -60;
    game->npcs[1].use_ai_dialogue = 1;
    strcpy(game->npcs[1].personality, "ambitious, ruthless, power-hungry, believes might makes right");
    strcpy(game->npcs[1].backstory, "Feel to darkness after betrayal, seeks absolute power. From a ruined noble family.");
    generate_dialogue_tree(&game->npcs[1]);

    strcpy(game->npcs[2].name, "Zephyr the Merchant");
    game->npcs[2].health = 60;
    game->npcs[2].max_health = 60;
    game->npcs[2].strength = 8;
    game->npcs[2].defense = 6;
    game->npcs[2].is_hostile = 0;
    game->npcs[2].morality = 10;
    game->npcs[2].use_ai_dialogue = 1;
    strcpy(game->npcs[2].personality, "mysterious, opportunistic, netural, knows many secrets");
    strcpy(game->npcs[2].backstory, "Travelling merchant who claims to have connections everywhere.");
    generate_dialogue_tree(&game->npcs[2]);

    game->state = PEACEFUL;
    game->morality = 0;
    game->game_progress = 0;

    initialize_quests(game);
    system("mkdir -p data");

    printf("Game initialized successfully.\n");
    press_enter_to_continue();
}

void character_creation(Character *player) {
    printf("\n=== CHARACTER CREATION ===\n");

    printf("Enter your name: ");
    scanf("%s", player->name);

    printf("\nChoose your class:\n");
    printf("1. Warrior - High strength and health\n");
    printf("2. Mage - High intelligence and mana\n");
    printf("3. Rogue - High agility\n");
    printf("4. Cleric - Balanced with healing\n");
    printf("Choice: ");

    int choice;

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            player->player_class = WARRIOR;
            player->health = player->max_health = 120;
            player->mana = player->max_mana = 30;
            player->strength = 15;
            player->defense = 12;
            player->agility = 8;
            player->intelligence = 5;
            break;
        case 2:
            player->player_class = MAGE;
            player->health = player->max_health = 80;
            player->mana = player->max_mana = 100;
            player->strength = 6;
            player->defense - 8;
            player->agility = 10;
            player->intelligence = 18;
            break;
        case 3:
            player->player_class = ROGUE;
            player->health = player->max_health = 90;
            player->mana = player->max_mana = 50;
            player->strength = 10;
            player->defense = 9;
            player->agility = 16;
            player->intelligence = 8;
            break;
        case 4:
            player->player_class = CLERIC;
            player->health = player->max_health = 100;
            player->mana = player->max_mana = 90;
            player->strength = 8;
            player->defense = 11;
            player->agility = 9;
            player->intelligence = 14;
            break;
        default:
            player->player_class = WARRIOR;
            break;
    }

    player->level = 1;
    player->experience = 0;
    player->gold = 50;

    strcpy(player->inventory[0].name, "Health Potion");
    player->inventory[0].type = HEALTH_POTION;
    player->inventory[0].value = 30;
    player->inventory[0].quantity = 3;
    player->inventory_count++;

    if (player->player_class == MAGE || player->player_class == CLERIC) {
         strcpy(player->inventory[1].name, "Mana Potion");
         player->inventory[1].type = MANA_POTION;
         player->inventory[1].value = 25;
         player->inventory[1].quantity = 2;
         player->inventory_count++;
    }

    clear_input_buffer();
}

void display_stats(Character *player) {
    printf("\n=== %s ===\n", player->name);
    printf("Class: ");
    switch(player->player_class) {
        case WARRIOR: printf("Warrior"); break;
        case MAGE: printf("Mage"); break;
        case ROGUE: printf("Rogue"); break;
        case CLERIC: printf("Cleric"); break;
    }

    printf(" | Level: %d\n", player->level);
    printf("HP %d/%d | MP: %d/%d\n", player->health, player->max_health, player->mana, player->max_mana);
    printf("STR: %d | DEF: %d | AGI: %d | INT: %d\n", player->strength, player->defense, player->agility, player->intelligence);
    printf("Gold: %d | Exp: %d\n", player->gold, player->experience);
}

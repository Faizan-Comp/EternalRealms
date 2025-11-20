#include "game.h"

void display_map(Game *game) {
    printf("Legend: P=You, N=NPC, E=Enemy, T=Tree, ~=Water, C=Chest, #=Wall\n");
    printf("        A=Altar, S=Shop, F=Final Boss, @=Portal\n\n");

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", game->map[y][x]);
        }
        printf("\n");
    }
}

void move_player(Game *game, char direction) {
    int new_x = game->player_x;
    int new_y = game->player_y;

    switch(tolower(direction)) {
        case 'w': new_y--; break;
        case 's': new_y++; break;
        case 'a': new_x--; break;
        case 'd': new_x++; break;
    }

    if (new_x < 0 || new_x >= MAP_WIDTH || new_y < 0 || new_y >= MAP_HEIGHT) {
        printf("You cannot move there!\n");
        press_enter_to_continue();
        return;
    }

    char target = game->map[new_y][new_x];

    if (target == '#' || target == 'T' || target == '~') {
        printf("You cannot move there!\n");
        press_enter_to_continue();
        return;
    }

    if (target == 'N' || target == 'A') {
        for (int i = 0; i < game->npc_count; i++) {
            int npc_x = 0, npc_y = 0;
            if ((target == 'N' && i == 0) || (target == 'A' && i == 2)) {
                game->current_npc = i;
                game->state = DIALOGUE;
                printf("You encounter %s!\n", game->npcs[i].name);
                if (i == 0) update_quest_progress(game, 0, 1);
                break;
            }
        }
    } else if (target == 'E') {
        game->current_npc = 1;
        game->state = COMBAT;
        printf("You are attacked by %s!\n", game->npcs[1].name);
    } else if (target == 'C') {
        printf("You found a chest! +50 gold!\n");
        game->player.gold += 50;
        game->map[new_y][new_x] = '.';
    } else if (target == 'S') {
        printf("You found a shop! (Shop system not yet implemented)\n");
    } else if (target == 'F') {
        printf("The Final Boss awaits! Prepare for battle!\n");
    }
    
    game->map[game->player_y][game->player_x] = '.';
    game->player_x = new_x;
    game->player_y = new_y;
    game->map[game->player_y][game->player_x] = 'P';
    
    generate_random_encounter(game);
}

void generate_random_encounter(Game *game) {
    int encounter_chance = rand() % 100;

    if (encounter_chance < 15 && game->state == PEACEFUL) {
        int encounter_type = rand() % 3;

        switch(encounter_type) {
            case 0:
                if (game->npc_count < MAX_NPCS - 1) {
                    int new_npc = game->npc_count++;
                    const char *beast_names[] = {"Wild Wolf", "Angry Bear", "Giant Spider"};
                    strcpy(game->npcs[new_npc].name, beast_names[rand() % 3]);
                    game->npcs[new_npc].health = 40 + (rand() % 30);
                    game->npcs[new_npc].max_health = game->npcs[new_npc].health;
                    game->npcs[new_npc].strength = 8 + (rand() % 6);
                    game->npcs[new_npc].defense = 5 + (rand() % 4);
                    game->npcs[new_npc].is_hostile = 1;
                    game->npcs[new_npc].morality = -30;
                    game->npcs[new_npc].use_ai_dialogue = 0;

                    game->current_npc = new_npc;
                    game->state = COMBAT;
                    printf("A %s attacks!\n", game->npcs[new_npc].name);
                }
                break;

            case 1:
                {
                    int gold_found = 20 + (rand() % 50);
                    game->player.gold += gold_found;
                    printf("You found hidden treasure! +%d gold!\n", gold_found);
                    press_enter_to_continue();
                }
                break;
            case 2: // Mysterious stranger
                if (game->npc_count < MAX_NPCS - 1) {
                    int new_npc = game->npc_count++;
                    strcpy(game->npcs[new_npc].name, "Mysterious Stranger");
                    game->npcs[new_npc].health = 60;
                    game->npcs[new_npc].max_health = 60;
                    game->npcs[new_npc].strength = 10;
                    game->npcs[new_npc].defense = 8;
                    game->npcs[new_npc].is_hostile = 0;
                    game->npcs[new_npc].morality = (rand() % 200) - 100;
                    game->npcs[new_npc].use_ai_dialogue = 1;
                    strcpy(game->npcs[new_npc].personality, "mysterious, enigmatic, knows secrets, unpredictable");
                    strcpy(game->npcs[new_npc].backstory, "A wanderer who appears when least expected. Their origins and motives are unknown.");
                    generate_dialogue_tree(&game->npcs[new_npc]);
                    
                    game->current_npc = new_npc;
                    game->state = DIALOGUE;
                    printf("A mysterious stranger approaches...\n");
                }
                break;
        }
    }
}

void update_map_progression(Game *game) {
    if (game->game_progress > 30 && game->game_progress <= 60) {
        game->map[4][4] = 'A';
        game->map[6][12] = 'S';
    } else if (game->game_progress > 60) {
        game->map[9][18] = 'F';
        game->map[1][1] = '@';
    }
}

void update_game_state(Game *game) {
    if (game->player.health <= 0) {
        game->state = GAME_OVER;
        printf("You have been defeated!\n");
        return;
    }

    if (game->game_progress >= 100) {
        game->state = VICTORY;
        if (game->morality >= 80) game->ending = ENDING_PEACE;
        else if (game->morality <= -80) game->ending = ENDING_CONQUEST;
        else if (game->morality >= 40) game->ending = ENDING_BETRAYAL;
        else if (game->morality <= -40) game->ending = ENDING_SACRIFICE;
        else game->ending = ENDING_BALANCE;
    }

    update_map_progression(game);
}
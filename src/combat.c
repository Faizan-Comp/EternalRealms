#include "game.h"

void display_combat_menu(Character *player) {
    printf("\nCombat Options:\n");
    printf("1. Attack\n");
    printf("2. Use Item\n");
    printf("3. Special Ability\n");
    printf("4. Flee\n");
    printf("Current Mana: %d/%d\n", player->mana, player->max_mana);
}

void use_special_ability(Character *player, NPC *npc) {
    int mana_cost = 0;
    int effect = 0;

    switch(player->player_class) {
        case WARRIOR:
            if (player->mana >= 10) {
                mana_cost = 10;
                effect = player->strength * 2;
                npc->health -= effect;
                printf("You use Mighty Blow! Deal %d damage!\n", effect);
            }
            break;
        case MAGE:
            if (player->mana >= 15) {
                mana_cost = 15;
                effect = player->intelligence * 3;
                npc->health -= effect;
                printf("You cast Fireball! Deal %d damage!\n", effect);
            }
            break;
        case ROGUE:
            if (player->mana >= 8) {
                mana_cost = 8;
                effect = player->agility * 2;
                npc->health -= effect;
                printf("You use Sneak Attack! Deal %d damage!\n", effect);
                printf("Quick reflexes grant you another turn!\n");
            }
            break;
        case CLERIC:
            if (player->mana >= 12) {
                mana_cost = 12;
                effect = player->intelligence * 2;
                player->health += effect;
                if (player->health > player->max_health) {
                    player->health = player->max_health;
                }
                printf("You cast Heal! Restore %d health!\n");
            }
            break;
    }

    if (mana_cost > 0 && player->mana >= mana_cost) {
        player->mana -= mana_cost;
    } else if (mana_cost > 0) {
        printf("Not enough Mana!\n");
    }
}

void handle_combat(Game *game, int npc_index) {
    NPC *npc = &game->npcs[npc_index];
    Character *player = &game->player;

    if (npc->use_ai_dialogue && !npc->is_hostile) {
        printf("Would you like to speak with %s before fighting? (y/n): ", npc->name);
        char choice;
        scanf(" %c", &choice);
        clear_input_buffer();

        if (tolower(choice) == 'y') {
            game->state = DIALOGUE;
            return;
        }
    }

    int combat_active = 1;
    int player_turn = 1;

    while (combat_active && player->health > 0 && npc->health > 0) {
        system("clear");
        printf("=== COMBAT ===\n");
        printf("%s: %d/%d HP\n", player->name, player->health, player->max_health);
        printf("%s: %d/%d HP\n", npc->name, npc->health, npc->max_health);
        printf("\n");

        if (player_turn) {
            printf("Your turn!\n");
            display_combat_menu(player);
            printf("Choice: ");

            int choice;
            scanf("%d", &choice);

            switch(choice) {
                case 1: {
                    int damage = calculate_damage(player->strength, npc->defense);
                    npc->health -= damage;
                    printf("You deal %d damage to %s!\n", damage, npc->name);
                    break;
                }
                case 2:
                    display_inventory(player);
                    printf("Choose an item to use: ");
                    int item_choice;
                    scanf("%d", &item_choice);
                    if (item_choice > 0 && item_choice <= player->inventory_count) {
                        use_item(player, item_choice - 1);
                    }
                    break;
                case 3:
                    use_special_ability(player, npc);
                    break;
                case 4:
                    if (rand() % 100 < player->agility) {
                        printf("You successfully fled!\n");
                        combat_active = 0;
                    } else {
                        printf("You failed to flee!\n");
                    }
                    break;
                default:
                    printf("Invalid choice!\n");
                    continue;
            }
        } else {
            printf("%s's turn!\n", npc->name);
            int damage = calculate_damage(npc->strength, player->defense);
            player->health -= damage;
            printf("%s deals %d damage to you!\n", npc->name, damage);
        }

        player_turn = !player_turn;
        printf("\nPress enter to continue...");
        clear_input_buffer();
        getchar();
    }

    if (player->health <= 0) {
        game->state = GAME_OVER;
    } else if (npc->health <= 0) {
        printf("You defeated %s!\n", npc->name);
        int exp_gain = calculate_experience_gain(npc->max_health, npc->strength);
        player->experience += exp_gain;
        printf("Gained %d experience!\n", exp_gain);

        check_level_up(player);

        if (strcmp(npc->name, "Dark Knight Malakor") == 0) {
            update_quest_progress(game, 1, 2);
        }

        game->state = PEACEFUL;
        game->map[game->player_y][game->player_x] = '.';
    }

    press_enter_to_continue();
}
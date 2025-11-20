#include "game.h"

int main() {
    Game game;
    char input;
    int running = 1;

    srand(time(NULL));

    printf("=== ETERNAL REALMS RPG ===\n");
    printf("1. New Game\n2. Load Game\n Choice: ");
    scanf("%c", &input);
    clear_input_buffer();

    if (input == '2') {
        load_game(&game);
    } else {
        initialize_game(&game);
    }

    while (running) {
        system("clear");

        // === MAIN FIX ===
        // Check the game state *before* processing movement.
        if (game.state == COMBAT) {
            handle_combat(&game, game.current_npc);
        } else if (game.state == DIALOGUE) {
            handle_dialogue(&game);
        } else if (game.state == PEACEFUL) {
            // This is your original code, now correctly nested.
            printf("=== ETERNAL REALMS ===\n");
            display_map(&game);
            printf("\n"); 
            display_stats(&game.player);
            printf("Morality: %d (%s)\n", game.morality, get_morality_description(game.morality));
            printf("Progress: %d/100\n", game.game_progress);

            printf("\nCommands: (W)Up (S)Down (A)Left (D)Right\n");
            printf("         (I)Inventory (L)Quest Log (Q)Quit\n");
            printf("Choice: ");
            scanf(" %c", &input);
            clear_input_buffer();

            switch(tolower(input)) {
                case 'w': case 's': case 'a': case 'd':
                    move_player(&game, input);
                    break;
                case 'i':
                    display_inventory(&game.player);
                    break;
                case 'l':
                    display_quest_log(&game);
                    break;
                case 'q':
                    printf("Save game? (y/n): "); 
                    scanf(" %c", &input);
                    if (tolower(input) == 'y') {
                        save_game(&game);
                    }
                    running = 0;
                    break;
                default:
                    printf("Invalid command!\n");
                    press_enter_to_continue();
                    break;
            }
        }

        update_game_state(&game);

        if (game.state == GAME_OVER || game.state == VICTORY) {
            running = 0;
        }
    }

    if (game.state == VICTORY) {
        printf("\n=== VICTORY! ===\n");
        switch(game.ending) {
            case ENDING_PEACE:
                printf("Peace ending: You brought harmony to the realm.\n");
                break;
            case ENDING_CONQUEST:
                printf("Conquest ending: You ruled through strength and fear.\n");
                break;
            case ENDING_SACRIFICE:
                printf("Sacrifice ending: You gave everything for others.\n");
                break;
            case ENDING_BETRAYAL:
                printf("Betrayal ending: You took what you wanted.\n");
                break;
            case ENDING_BALANCE:
                printf("Balance ending: You maintained the balance.\n");
                break;
            default:
                printf("Your journey has concluded.\n");
                break;
        }
    } else if (game.state == GAME_OVER) {
        printf("\n=== GAME OVER ===\n");
        printf("Your journey ends here...\n");
    }

    free_ai_model();
    printf("Thank you for playing Eternal Realms!\n");
    return 0;
}
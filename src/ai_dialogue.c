#include "game.h"

void generate_dialogue_tree(NPC *npc) {
    npc->dialogue_tree = (DialogueNode*)malloc(3 * sizeof(DialogueNode));
    if (npc->dialogue_tree == NULL) {
        printf("Memory allocation failed for dialogue tree!\n");
        return;
    }
    npc->current_dialogue = 0;

    strcpy(npc->dialogue_tree[0].question, "Greetings, traveler. What brings you to these lands?");
    strcpy(npc->dialogue_tree[0].choices[0], "I seek knowledge and wisdom");
    strcpy(npc->dialogue_tree[0].choices[1], "I'm looking for treasure and power");
    strcpy(npc->dialogue_tree[0].choices[2], "I'm lost and need guidance");
    strcpy(npc->dialogue_tree[0].choices[3], "None of your business");
    npc->dialogue_tree[0].choice_points[0] = 5;
    npc->dialogue_tree[0].choice_points[1] = 3;
    npc->dialogue_tree[0].choice_points[2] = 7;
    npc->dialogue_tree[0].choice_points[3] = 1;
    npc->dialogue_tree[0].morality_shift[0] = 2;
    npc->dialogue_tree[0].morality_shift[1] = -2;
    npc->dialogue_tree[0].morality_shift[2] = 4;
    npc->dialogue_tree[0].morality_shift[3] = 0;
    npc->dialogue_tree[0].next_dialogue[1] = 1;
    npc->dialogue_tree[0].next_dialogue[2] = 1;
    npc->dialogue_tree[0].next_dialogue[3] = 1;
}

void handle_dialogue(Game *game) {
    NPC *npc = &game->npcs[game->current_npc];

    if (npc->use_ai_dialogue) {
        printf("\n=== AI-Powered-Dialogue ===\n");
        handle_ai_dialogue(game);
    } else {
        printf("\n === DIALOGUE ===\n");
        handle_traditional_dialogue(game);
    }
}

void handle_traditional_dialogue(Game *game) {
    NPC *npc = &game->npcs[game->current_npc];
    DialogueNode *current = &npc->dialogue_tree[npc->current_dialogue];

    printf("Speaking with %s\n", npc->name);
    printf("%s\n\n", current->question);

    for (int i = 0; i < MAX_CHOICES; i++) {
        if (strlen(current->choices[i]) > 0) {
            printf("%d. %s\n", i + 1, current->choices[i]);
        }
    }

    int choice;
    printf("\nYour choice: ");
    scanf("%d", &choice);
    clear_input_buffer();
    choice--;

    if (choice < 0 || choice >= MAX_CHOICES || strlen(current->choices[choice]) == 0) {
        printf("Invalid choice!\n");
        return;
    }

    game->morality += current->morality_shift[choice];
    game->game_progress += current->choice_points[choice];

    printf("\n%s: ", npc->name);
    if (npc->morality > 50) {
        printf("Your choices shape your destiny. Choose wisely.\n");
    } else if (npc->morality < -50) {
       printf("Power awaits those bold enough to take it.\n"); 
    } else {
        printf("Interesting choice. We shall see where it leads.\n");
    }

    if (current->next_dialogue[choice] != -1) {
        npc->current_dialogue = current->next_dialogue[choice];
    } else {
        game->state = PEACEFUL;
        printf("Dialogue ended.\n");
    }

    press_enter_to_continue();
}

void handle_ai_dialogue(Game *game) {
    NPC *npc = &game->npcs[game->current_npc];
    Character *player = &game->player;

    printf("=== CONVERSATION WITH %s", npc->name);
    printf("Personality: %s\n", npc->personality);
    printf("\nYou can type ANYTHING you want to say\n");
    printf("Commands: 'quit' to end, 'help for options\n\n");

    char conversation_active = 1;
    char player_input[256];

    char* history = load_conversation_history(npc->name);

    AI_Response initial_response  = generate_ai_response(npc->name, npc->personality, npc->backstory, npc->morality, "Greetings, I'm new to these lands.", history, game->morality, get_player_class_name(player->player_class));

    printf("%s: %s\n", npc->name, initial_response.response);
    game->morality += initial_response.morality_shift;
    game->game_progress += abs(initial_response.morality_shift);
    printf("[Morality shifted by %+d], now: %d\n\n", initial_response.morality_shift, game->morality);

    while (conversation_active) {
        printf("You: ");
        fgets(player_input, sizeof(player_input), stdin);
        player_input[strcspn(player_input, "\n")] = 0;

        if (strcasecmp(player_input, "quit") == 0 || strcasecmp(player_input, "exit") == 0) {
            conversation_active = 0;
            printf("Ending conversation...\n");
            break;
        }

        if (strcasecmp(player_input, "help") == 0) {
            printf("\n=== HELP ===\n");
            printf("Just type what you want to say. Examples:\n");
            printf("    - 'Tell me about yourself'\n");
            printf("    - 'What do you know about this land?'\n");
            printf("    - 'I need help with...'");
            printf("    - 'What's your opinion on...'\n");
            printf("\nSpecial Commands\n");
            printf("    quit, exit - End conversation\n");
            printf("    stats - Show your status\n");
            printf("    morality - Check your morality\n");
            printf("    history - Show conversation history\n\n");
            continue;
        }

        if (strcasecmp(player_input, "stats") == 0) {
            display_stats(player);
            continue;
        }

        if (strcasecmp(player_input, "morality") == 0) {
            printf("Your morality: %d (%s)\n", game->morality, get_morality_description(game->morality));
            continue;
        }

        if (strcasecmp(player_input, "history") == 0) {
            printf("\nConversation Hisotry:\n%s\n", history);
            continue;
        }

        if (strlen(player_input) == 0) {
            continue;
        }

        history = load_conversation_history(npc->name);
        AI_Response response = generate_ai_response(npc->name, npc->personality, npc->backstory, npc->morality, player_input, history, game->morality, get_player_class_name(player->player_class));

        printf("\n%s: %s\n", npc->name, response.response);

        game->morality += response.morality_shift;
        game->game_progress += abs(response.morality_shift);

        printf("[Morality shifted by %+d, now: %d (%s)]\n", response.morality_shift, game->morality, get_morality_description(game->morality));

        if (game->morality > 90 || game->morality < -90) {
            printf("\nThe conversation has reached a natural conclusion. \n");
            conversation_active = 0;
        }

        if (strcmp(npc->name, "Elder Wisdom") == 0 && game->morality > 30) {
            update_quest_progress(game, 0, 1);
        }

        printf("\n");
    }

    game->state = PEACEFUL;
    printf("Returning to exploration...\n");
    press_enter_to_continue();
}
#include "game.h"

void initialize_quests(Game *game) {
    strcpy(game->quest_log[0].title, "The First Step");
    strcpy(game->quest_log[0].description, "Speak with Elder Wisdom to learn about this land.");
    game->quest_log[0].required_item = -1;
    game->quest_log[0].required_kills = 0;
    game->quest_log[0].reward_gold = 50;
    game->quest_log[0].reward_exp = 25;
    game->quest_log[0].completed = 0;
    game->quest_log[0].active = 1;

    strcpy(game->quest_log[1].title, "Prove Your Strength");
    strcpy(game->quest_log[1].description, "Defeat Dark Knight Malakor to prove your worth.");
    game->quest_log[1].required_item = -1;
    game->quest_log[1].required_kills = 1;
    game->quest_log[1].reward_gold = 100;
    game->quest_log[1].reward_exp = 50;
    game->quest_log[1].completed = 0;
    game->quest_log[1].active = 0;

    strcpy(game->quest_log[2].title, "Path of Conviction");
    strcpy(game->quest_log[2].description, "Reach either high good or high evil morality");
    game->quest_log[2].required_item = -1;
    game->quest_log[2].required_kills = 0;
    game->quest_log[2].reward_gold = 75;
    game->quest_log[2].reward_exp = 40;
    game->quest_log[2].completed = 0;
    game->quest_log[2].active = 1;

    game->current_quest_count = 3;
}

void update_quest_progress(Game *game, int quest_id, int progress) {
    if (quest_id >= 0 && quest_id < game->current_quest_count && game->quest_log[quest_id].active){
        if (progress == 1) {
            if (quest_id == 0) {
                game->quest_log[0].completed = 1;
                game->quest_log[1].active = 1;
                printf("\n*** QUEST: 'The First Step' completed! ***\n");
                printf("*** NEW QUEST: 'Prove your Strength' activated!\n");

                game->player.gold += game->quest_log[0].reward_gold;
                game->player.experience += game->quest_log[0].reward_exp;
                printf("Reward: %d gold and %d experience!\n", game->quest_log[0].reward_gold, game->quest_log[0].reward_exp);
                press_enter_to_continue();
            }
        } else if (progress == 2) {
            if (quest_id == 1) {
                game->quest_log[1].completed = 1;
                printf("\n QUEST: Prove Your Strength' completed! ***\n");
                game->player.gold += game->quest_log[1].reward_gold;
                game->player.experience += game->quest_log[1].reward_exp;
                printf("Reward: %d gold and %d experience!\n", game->quest_log[1].reward_gold, game->quest_log[1].reward_exp);
                press_enter_to_continue();
            }
        }

        if (quest_id == 2 || (game->quest_log[2].active && (game->morality >= 70 || game->morality <= -70))) {
            game->quest_log[2].completed = 1;
            printf("\n*** QUEST: 'Path of Conviction' completed! ***\n");
            printf("you have firmly established your moral alignment: %s\n", get_morality_description(game->morality));
            game->player.gold += game->quest_log[2].reward_gold;
            game->player.experience += game->quest_log[2].reward_exp;
            printf("Reward %d gold and %d experience!\n", game->quest_log[2].reward_gold, game->quest_log[2].reward_exp);
            press_enter_to_continue();
        }
    }
}

void display_quest_log(Game *game) {
    printf("\n=== QUEST LOG ===\n");
    int active_quests = 0;

    for (int i = 0; i < game->current_quest_count; i++) {
        if (game->quest_log[i].active || game->quest_log[i].completed) {
            printf("\n%s\n", game->quest_log[i].title);
            printf("Description: %s\n", game->quest_log[i].description);
            printf("Status: %s\n", game->quest_log[i].completed ? "COMPLETED" : "IN PROGRESS");
            if (game->quest_log[i].completed) {
                printf("Reward: %d gold, %d exp\n", game->quest_log[i].reward_gold, game->quest_log[i].reward_exp);
            } else if (i == 2) {
                printf("Progress: Morality %d/%s\n", abs(game->morality), game->morality >= 0 ? "70 Good" : "70 Evil");
            }
            printf("-------------------\n");
            active_quests++;
        }
    }

    if (active_quests == 0) {
        printf("No active quests.\n");
    }

    press_enter_to_continue();
}
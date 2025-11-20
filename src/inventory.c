#include "game.h"

void display_inventory(Character *player) {
    printf("\n=== INVENTORY ===\n");
    printf("Gold: %d\n\n", player->gold);

    if (player->inventory_count == 0) {
        printf("Inventory is empty.\n");
    } else {
        for (int i = 0; i < player->inventory_count; i++) {
            printf("%d. %s", i + 1, player->inventory[i].name);
            if (player->inventory[i].quantity > 1) {
                printf("  (x%d)", player->inventory[i].quantity);
            }
            printf(" - ");
            switch(player->inventory[i].type) {
                case HEALTH_POTION: printf("Restores %d HP", player->inventory[i].value); break;
                case MANA_POTION: printf("Restores %d MP", player->inventory[i].value); break;
                case STRENGTH_POTION: printf("+5 Strtength"); break;
                case DEFENSE_POTION: printf("+5 Defense"); break;
                case KEY_ITEM: printf("Quest Item"); break;
            }
            printf("\n");
        }
    }

    printf("\nPress enter to continue...");
    clear_input_buffer();
    getchar();
}

void use_item(Character *player, int item_index) {
    if (item_index < 0 || item_index >= player->inventory_count) {
        printf("Invalid item!\n");
        return;
    }

    Item *item = &player->inventory[item_index];

    switch(item->type) {
        case HEALTH_POTION:
            player->health += item->value;
            if (player->health > player->max_health) {
                player->health = player->max_health;
            }
            printf("Restored %d health! HP: %d/%d\n", item->value, player->health, player->max_health);
            break;
        case MANA_POTION:
            player->mana += item->value;
            if (player->mana > player->max_mana) {
                player->mana = player->max_mana;
            }
            printf("Restored %d mana! MP: %d/%d\n", item->value, player->mana, player->max_mana);
            break;
        case STRENGTH_POTION:
            player->strength += 5;
            printf("Strength increased by 5! STR: %d\n", player->strength);
            break;
        case DEFENSE_POTION:
            player->defense += 5;
            printf("Defense increased by 5! DEF %d\n", player->defense);
            break;
        default:
            printf("This item cannot be used directly.\n");
            return;
    }

    item->quantity--;
    if (item->quantity <= 0) {
        for (int i = item_index; i < player->inventory_count - 1; i++) {
            player->inventory[i] = player->inventory[i + 1];
        }

        player->inventory_count--;
    }
}
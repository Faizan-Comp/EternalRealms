#include "game.h"

void save_game(Game *game) {
    FILE *file = fopen("savegame.dat", "wb");
    if (file) {
        fwrite(game, sizeof(Game), 1, file);
        fclose(file);
        printf("Game saved successfully!\n");
    } else {
        printf("Error saving game!\n");
    }
}

void load_game(Game *game) {
    FILE *file = fopen("savegame.dat", "rb");
    if (file) {
        fread(game, sizeof(Game), 1, file);
        fclose(file);
        printf("Game loaded successfully!\n");

        init_ai_model("models/LFM2-8B-A1B-Q6_K.gguf");
    } else {
        printf("No save game found! Starting new game...\n");
        initialize_game(game);
    }
}
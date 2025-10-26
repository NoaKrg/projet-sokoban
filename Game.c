#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

Game* init_game() {
    Game* game = (Game*)malloc(sizeof(Game));
    if (game == NULL) {
        printf("Erreur d'allocation mémoire\n");
        exit(1);
    }
    
    game->moves_count = 0;
    game->game_over = 0;
    
    srand(time(NULL));
    
    init_map(game);
    generate_elements(game);
    
    return game;
}

int check_win(Game* game) {
    return positions_equal(game->box, game->target);
}

int check_lose(Game* game) {
    // Vérifier si la boîte est dans un coin
    int corner = (game->box.x == 1 && game->box.y == 1) ||
                (game->box.x == 1 && game->box.y == game->size - 2) ||
                (game->box.x == game->size - 2 && game->box.y == 1) ||
                (game->box.x == game->size - 2 && game->box.y == game->size - 2);
    
    if (corner) {
        return 1;
    }
    
    // Vérifier si la boîte est bloquée horizontalement
    if (game->grid[game->box.y][game->box.x - 1] == '#' && 
        game->grid[game->box.y][game->box.x + 1] == '#') {
        return 1;
    }
    
    // Vérifier si la boîte est bloquée verticalement
    if (game->grid[game->box.y - 1][game->box.x] == '#' && 
        game->grid[game->box.y + 1][game->box.x] == '#') {
        return 1;
    }
    
    return 0;
}

void update_game_state(Game* game) {
    if (check_win(game)) {
        game->game_over = 1;
        printf("\n🎉 VICTOIRE! La boite est sur la cible! 🎉\n");
    } else if (check_lose(game)) {
        game->game_over = 1;
        printf("\n💀 DEFAITE! La boite est bloquee! 💀\n");
    }
}

void save_game(Game* game) {
    FILE* file = fopen("end.txt", "w");
    if (file == NULL) {
        printf("Erreur lors de la sauvegarde.\n");
        return;
    }
    
    fprintf(file, "Partie terminee - %d mouvements\n", game->moves_count);
    fprintf(file, "Etat final:\n");
    for (int i = 0; i < game->size; i++) {
        for (int j = 0; j < game->size; j++) {
            fprintf(file, "%c ", game->grid[i][j]);
        }
        fprintf(file, "\n");
    }
    
    if (check_win(game)) {
        fprintf(file, "RESULTAT: VICTOIRE\n");
    } else {
        fprintf(file, "RESULTAT: DEFAITE\n");
    }
    
    fclose(file);
    printf("Partie sauvegardee dans end.txt\n");
}

void free_game(Game* game) {
    free_map(game);
    free(game);
}
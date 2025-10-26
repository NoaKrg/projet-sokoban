#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

void init_map(Game* game) {
    game->size = MAP_SIZE;
    
    // Allocation mémoire pour la grille
    game->grid = (char**)malloc(game->size * sizeof(char*));
    for (int i = 0; i < game->size; i++) {
        game->grid[i] = (char*)malloc(game->size * sizeof(char));
    }
    
    // Initialisation des bordures et cases vides
    for (int i = 0; i < game->size; i++) {
        for (int j = 0; j < game->size; j++) {
            if (i == 0 || i == game->size - 1 || j == 0 || j == game->size - 1) {
                game->grid[i][j] = '#'; // Murs
            } else {
                game->grid[i][j] = ' '; // Cases vides
            }
        }
    }
    
    // Ajout de quelques obstacles internes
    for (int i = 2; i < game->size - 2; i += 2) {
        for (int j = 2; j < game->size - 2; j += 2) {
            if (rand() % 4 == 0) {
                game->grid[i][j] = '#';
            }
        }
    }
}

void generate_elements(Game* game) {
    int corner;
    
    // Génération de la cible (.)
    do {
        game->target.x = (rand() % (game->size - 2)) + 1;
        game->target.y = (rand() % (game->size - 2)) + 1;
    } while (game->grid[game->target.y][game->target.x] == '#');
    game->grid[game->target.y][game->target.x] = '.';
    
    // Génération de la boîte (X) - pas dans un coin
    do {
        game->box.x = (rand() % (game->size - 2)) + 1;
        game->box.y = (rand() % (game->size - 2)) + 1;
        
        // Vérifier si la boîte est dans un coin
        corner = (game->box.x == 1 && game->box.y == 1) ||
                (game->box.x == 1 && game->box.y == game->size - 2) ||
                (game->box.x == game->size - 2 && game->box.y == 1) ||
                (game->box.x == game->size - 2 && game->box.y == game->size - 2);
               
    } while (game->grid[game->box.y][game->box.x] == '#' || 
             positions_equal(game->box, game->target) ||
             corner);
    game->grid[game->box.y][game->box.x] = 'X';
    
    // Génération du joueur (O)
    do {
        game->player.x = (rand() % (game->size - 2)) + 1;
        game->player.y = (rand() % (game->size - 2)) + 1;
    } while (game->grid[game->player.y][game->player.x] == '#' ||
             positions_equal(game->player, game->target) ||
             positions_equal(game->player, game->box));
    game->grid[game->player.y][game->player.x] = 'O';
}

void display_map(Game* game) {
    printf("\n");
    for (int i = 0; i < game->size; i++) {
        for (int j = 0; j < game->size; j++) {
            printf("%c ", game->grid[i][j]);
        }
        printf("\n");
    }
    printf("Mouvements: %d\n", game->moves_count);
}

void free_map(Game* game) {
    for (int i = 0; i < game->size; i++) {
        free(game->grid[i]);
    }
    free(game->grid);
}
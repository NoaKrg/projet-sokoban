#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int is_valid_position(Game* game, int x, int y) {
    return (x >= 0 && x < game->size && y >= 0 && y < game->size);
}

void update_player_position(Game* game, int new_x, int new_y) {
    // Effacer ancienne position
    if (positions_equal(game->player, game->target)) {
        // Si le joueur quitte la cible, remettre la cible
        game->grid[game->player.y][game->player.x] = '.';
    } else {
        game->grid[game->player.y][game->player.x] = ' ';
    }
    
    // Mettre à jour la position
    game->player.x = new_x;
    game->player.y = new_y;
    
    // Si le joueur arrive sur la cible
    if (positions_equal(game->player, game->target)) {
        game->grid[game->player.y][game->player.x] = 'O';
    } else {
        game->grid[game->player.y][game->player.x] = 'O';
    }
}

void update_box_position(Game* game, int new_x, int new_y) {
    // Effacer ancienne position
    if (positions_equal((Position){game->box.x, game->box.y}, game->target)) {
        // Si la boîte quitte la cible, remettre la cible
        game->grid[game->box.y][game->box.x] = '.';
    } else {
        game->grid[game->box.y][game->box.x] = ' ';
    }
    
    // Mettre à jour la position
    game->box.x = new_x;
    game->box.y = new_y;
    
    // Dessiner la boîte à la nouvelle position
    game->grid[game->box.y][game->box.x] = 'X';
}

int positions_equal(Position p1, Position p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}
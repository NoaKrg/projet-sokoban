#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int can_move(Game* game, int dx, int dy) {
    int new_x = game->player.x + dx;
    int new_y = game->player.y + dy;
    
    // Vérifier les limites
    if (!is_valid_position(game, new_x, new_y)) {
        return 0;
    }
    
    // Vérifier les murs
    if (game->grid[new_y][new_x] == '#') {
        return 0;
    }
    
    // Vérifier si on pousse une boîte
    if (positions_equal(game->box, (Position){new_x, new_y})) {
        int box_new_x = game->box.x + dx;
        int box_new_y = game->box.y + dy;
        
        // Vérifier si la boîte peut être poussée
        if (!is_valid_position(game, box_new_x, box_new_y) || 
            game->grid[box_new_y][box_new_x] == '#') {
            return 0;
        }
    }
    
    return 1;
}

void move_up(Game* game) {
    if (can_move(game, 0, -1)) {
        int new_x = game->player.x;
        int new_y = game->player.y - 1;
        
        // Si on pousse une boîte
        if (positions_equal(game->box, (Position){new_x, new_y})) {
            update_box_position(game, game->box.x, game->box.y - 1);
        }
        
        update_player_position(game, new_x, new_y);
        game->moves_count++;
    }
}

void move_down(Game* game) {
    if (can_move(game, 0, 1)) {
        int new_x = game->player.x;
        int new_y = game->player.y + 1;
        
        // Si on pousse une boîte
        if (positions_equal(game->box, (Position){new_x, new_y})) {
            update_box_position(game, game->box.x, game->box.y + 1);
        }
        
        update_player_position(game, new_x, new_y);
        game->moves_count++;
    }
}

void move_left(Game* game) {
    if (can_move(game, -1, 0)) {
        int new_x = game->player.x - 1;
        int new_y = game->player.y;
        
        // Si on pousse une boîte
        if (positions_equal(game->box, (Position){new_x, new_y})) {
            update_box_position(game, game->box.x - 1, game->box.y);
        }
        
        update_player_position(game, new_x, new_y);
        game->moves_count++;
    }
}

void move_right(Game* game) {
    if (can_move(game, 1, 0)) {
        int new_x = game->player.x + 1;
        int new_y = game->player.y;
        
        // Si on pousse une boîte
        if (positions_equal(game->box, (Position){new_x, new_y})) {
            update_box_position(game, game->box.x + 1, game->box.y);
        }
        
        update_player_position(game, new_x, new_y);
        game->moves_count++;
    }
}
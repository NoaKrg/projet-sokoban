#ifndef GAME_H
#define GAME_H

#define MAP_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char** grid;
    int size;
    Position player;
    Position box;
    Position target;
    int moves_count;
    int game_over;
} Game;

// Fonctions map.c
void init_map(Game* game);
void generate_elements(Game* game);
void display_map(Game* game);
void free_map(Game* game);

// Fonctions position.c
int is_valid_position(Game* game, int x, int y);
void update_player_position(Game* game, int new_x, int new_y);
void update_box_position(Game* game, int new_x, int new_y);
int positions_equal(Position p1, Position p2);

// Fonctions move.c
int can_move(Game* game, int dx, int dy);
void move_up(Game* game);
void move_down(Game* game);
void move_left(Game* game);
void move_right(Game* game);

// Fonctions game.c
Game* init_game();
int check_win(Game* game);
int check_lose(Game* game);
void update_game_state(Game* game);
void save_game(Game* game);
void free_game(Game* game);

#endif
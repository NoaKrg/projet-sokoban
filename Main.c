#include <stdio.h>
#include <stdlib.h>
#include "game.h"

// Fonction basique pour lire un caractère
char read_char() {
    char c;
    scanf(" %c", &c);
    return c;
}

void display_start() {
    printf("=== SOKOBAN TERMINAL ===\n");
    printf("But: Pousser la boite (X) vers la cible (.)\n");
    printf("Controles: z(Haut), q(Gauche), s(Bas), d(Droite)\n");
    printf("Appuyez sur Entree pour commencer...");
    getchar();
}

void display_win() {
    printf("\n✨ FELICITATIONS! ✨\n");
    printf("Vous avez gagne au Sokoban!\n");
}

void display_lose() {
    printf("\n😞 PARTIE TERMINEE 😞\n");
    printf("La boite est bloquee et ne peut plus bouger.\n");
}

void display_end() {
    printf("Merci d'avoir joue! A bientot!\n");
}

int main() {
    Game* game = init_game();
    char input;
    
    display_start();
    
    while (!game->game_over) {
        system("clear");
        
        // Affichage direct du plateau
        display_map(game);
        update_game_state(game);
        
        if (game->game_over) {
            break;
        }
        
        printf("\nMouvement (z/q/s/d): ");
        input = read_char();
        
        switch (input) {
            case 'z':
                move_up(game);
                break;
            case 's':
                move_down(game);
                break;
            case 'q':
                move_left(game);
                break;
            case 'd':
                move_right(game);
                break;
            default:
                printf("\nMouvement non valide! Utilisez z, q, s, d.\n");
                printf("Appuyez sur Entree pour continuer...");
                // Vider le buffer
                while (getchar() != '\n');
                break;
        }
        
        update_game_state(game);
    }
    
    if (check_win(game)) {
        display_win();
    } else {
        display_lose();
    }
    
    save_game(game);
    display_end();
    free_game(game);
    
    return 0;
}
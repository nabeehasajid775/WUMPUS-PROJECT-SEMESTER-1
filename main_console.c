#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_logic.h"

int main() {
    GameState game;
    char playagain = 'R';

    while (playagain == 'R' || playagain == 'r') {
        init_game(&game);

        while (game.gameOver == 0) {
            // Print Map
            for (int r = 0; r < SIZE; r++) {
                for (int c = 0; c < SIZE; c++) {
                    if (r == game.playerRow && c == game.playerCol) {
                        printf("P ");
                    } else if (game.visited[r][c]) {
                        printf("%c ", game.hint[r][c]);
                    } else {
                        printf("? ");
                    }
                }
                printf("\n");
            }

            if (strlen(game.message) > 0) {
                printf("%s\n", game.message);
                game.message[0] = '\0'; // Clear message after printing
            }

            printf("\nMOVE (W/S/A/D):");
            char move;
            scanf(" %c", &move);
            move_player(&game, move);
        }

        // Game Over screen
         if (strlen(game.message) > 0) {
                printf("%s\n", game.message);
         }

        printf("\nDo you want to play again?\nPress R to restart and E to exit! ");
        scanf(" %c", &playagain);
    }

    return 0;
}

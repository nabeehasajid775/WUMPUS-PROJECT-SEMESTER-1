#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "game_logic.h"

void init_game(GameState *game) {
    srand(time(NULL));

    // Clear grid and visited
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            game->grid[r][c] = EMPTY;
            game->visited[r][c] = 0;
            game->hint[r][c] = '.';
        }
    }

    game->playerRow = SIZE - 1;
    game->playerCol = 0;
    game->visited[game->playerRow][game->playerCol] = 1;
    game->gameOver = 0;
    strcpy(game->message, "Welcome to Wumpus World!");

    // Place Wumpus
    int wr, wc;
    do {
        wr = rand() % SIZE;
        wc = rand() % SIZE;
    } while (game->grid[wr][wc] != EMPTY || (wr == game->playerRow && wc == game->playerCol));
    game->grid[wr][wc] = WUMPUS;

    // Place Pits (3 pits)
    for (int i = 0; i < 3; i++) {
        int pr, pc;
        do {
            pr = rand() % SIZE;
            pc = rand() % SIZE;
        } while (game->grid[pr][pc] != EMPTY || (pr == game->playerRow && pc == game->playerCol));
        game->grid[pr][pc] = PITS;
    }

    // Place Treasure
    int tr, tc;
    do {
        tr = rand() % SIZE;
        tc = rand() % SIZE;
    } while (game->grid[tr][tc] != EMPTY || (tr == game->playerRow && tc == game->playerCol));
    game->grid[tr][tc] = TREASURE;

    // Generate Hints
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (game->grid[r][c] == WUMPUS) {
                if (r > 0 && game->grid[r-1][c] == EMPTY) game->hint[r-1][c] = 'S';
                if (r < SIZE-1 && game->grid[r+1][c] == EMPTY) game->hint[r+1][c] = 'S';
                if (c > 0 && game->grid[r][c-1] == EMPTY) game->hint[r][c-1] = 'S';
                if (c < SIZE-1 && game->grid[r][c+1] == EMPTY) game->hint[r][c+1] = 'S';
            }
            if (game->grid[r][c] == PITS) {
                 if (r > 0 && game->grid[r-1][c] == EMPTY) game->hint[r-1][c] = 'B';
                if (r < SIZE-1 && game->grid[r+1][c] == EMPTY) game->hint[r+1][c] = 'B';
                if (c > 0 && game->grid[r][c-1] == EMPTY) game->hint[r][c-1] = 'B';
                if (c < SIZE-1 && game->grid[r][c+1] == EMPTY) game->hint[r][c+1] = 'B';
            }
        }
    }
}

void move_player(GameState *game, char direction) {
    if (game->gameOver != 0) return;

    int newR = game->playerRow;
    int newC = game->playerCol;

    if (direction == 'W' || direction == 'w') newR--;
    else if (direction == 'S' || direction == 's') newR++;
    else if (direction == 'A' || direction == 'a') newC--;
    else if (direction == 'D' || direction == 'd') newC++;
    else {
        strcpy(game->message, "Invalid move! Use W/A/S/D.");
        return;
    }

    if (newR < 0 || newR >= SIZE || newC < 0 || newC >= SIZE) {
        strcpy(game->message, "You bumped into a wall!");
        return;
    }

    game->playerRow = newR;
    game->playerCol = newC;
    game->visited[newR][newC] = 1;
    game->message[0] = '\0'; // Clear previous message

    check_hints(game);

    int content = game->grid[newR][newC];
    if (content == WUMPUS) {
        strcpy(game->message, "Oh no! You stepped on the Wumpus. Game Over. :(");
        game->gameOver = -1;
    } else if (content == PITS) {
        strcpy(game->message, "Oops! You fell into a pit. Game Over. :(");
        game->gameOver = -1;
    } else if (content == TREASURE) {
        strcpy(game->message, "Congratulation! You found the treasure! :)");
        game->gameOver = 1;
    }
}

void check_hints(GameState *game) {
    char h = game->hint[game->playerRow][game->playerCol];
    if (h == 'S') strcat(game->message, "You smell a stench! ");
    if (h == 'B') strcat(game->message, "You feel a breeze! ");
}

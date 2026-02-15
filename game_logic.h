#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#define SIZE 5

// Cell contents
#define EMPTY 0
#define PLAYER 1
#define WUMPUS 2
#define PITS 3
#define TREASURE 4

typedef struct {
    int grid[SIZE][SIZE];
    int visited[SIZE][SIZE];
    char hint[SIZE][SIZE];
    int playerRow;
    int playerCol;
    int gameOver;      // 0 = playing, 1 = won, -1 = lost
    char message[256]; // Status message (e.g., "You smell a stench!")
} GameState;

void init_game(GameState *game);
void move_player(GameState *game, char direction);
void check_hints(GameState *game);

#endif

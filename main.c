
#include <stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 5
int main (){
  char playagain='R';
  while(playagain=='R' || playagain=='r'){
  int visited[SIZE][SIZE]={0};
  int grid[SIZE][SIZE];
  int WUMPUS = 2 ;
   int PITS = 3 ;
   int PLAYERrow = SIZE -1 ;
 int PLAYERcol = 0 ;
 visited[PLAYERrow][PLAYERcol]=1;
 char move ;

 srand(time(NULL));

  //making the grid
  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
        grid[row][col] = 0;  // 0 = empty
    }
}

 //placing wumpus randomly
 int wumpusrow = rand() % SIZE;
 int wumpuscol = rand() % SIZE;
 while(grid[wumpusrow][wumpuscol]!=0){
       wumpusrow = rand() % SIZE;
       wumpuscol = rand() % SIZE; }
       grid[wumpusrow][wumpuscol] = WUMPUS;
 //placing pits randomly
 int NUM_PITS=3;  //can change
  int pitrows[NUM_PITS];
  int pitcols[NUM_PITS];
 for(int i=0 ; i < NUM_PITS; i++){
 int pitrow = rand() % SIZE;
 int pitcol = rand() % SIZE;
 while(grid[pitrow][pitcol]!=0){
       pitrow = rand() % SIZE;
       pitcol = rand() % SIZE; }
       grid[pitrow][pitcol] = PITS;
       pitrows[i]= pitrow;
       pitcols[i]= pitcol;
       }
int TREASURE=4;
int treasurerow = rand() % SIZE;
int treasurecol = rand() % SIZE;
  while(grid[treasurerow][treasurecol]!=0){
     treasurerow = rand() % SIZE;
    treasurecol = rand() % SIZE;}
    grid[treasurerow][treasurecol]=TREASURE;

//initialize hint array and add stench and breeze
 char hint[SIZE][SIZE];
for(int r=0;r<SIZE;r++){
    for(int c=0;c<SIZE;c++){
        hint[r][c]='.';
    }
}
//stench around wumpus
if(wumpusrow>0 && grid[wumpusrow-1][wumpuscol]==0) hint[wumpusrow-1][wumpuscol]='S';
if(wumpusrow<SIZE-1 && grid[wumpusrow+1][wumpuscol]==0) hint[wumpusrow+1][wumpuscol]='S';
if(wumpuscol>0 && grid[wumpusrow][wumpuscol-1]==0) hint[wumpusrow][wumpuscol-1]='S';
if(wumpuscol<SIZE-1 && grid[wumpusrow][wumpuscol+1]==0) hint[wumpusrow][wumpuscol+1]='S';
//breeze around pits
for(int i=0;i<NUM_PITS;i++){
    int r = pitrows[i];
    int c = pitcols[i];
    if(r>0 && grid[r-1][c]==0) hint[r-1][c]='B';
    if(r<SIZE-1 && grid[r+1][c]==0) hint[r+1][c]='B';
     if(c>0 && grid[r][c-1]==0) hint[r][c-1]='B';
     if(c<SIZE-1 && grid[r][c+1]==0) hint[r][c+1]='B';
}
//game loop
  while (1){
    //Print map with player and hints
    for (int r = 0; r < SIZE; r++) {
    for (int c = 0; c < SIZE; c++) {
        if(r == PLAYERrow && c == PLAYERcol){
            printf("P ");}
            else if(visited[r][c]){
                printf("%c ",hint[r][c]);}
                else {
                    printf("? ");
                }
    }
printf("\n") ;
 }
    //show hint at players position
      if(hint[PLAYERrow][PLAYERcol]=='S'){
       printf("You smell a stench!\n");
   }
      if(hint[PLAYERrow][PLAYERcol]=='B'){
     printf("You smell a breeze!\n");
    }

    //ask for move
        printf("\nMOVE (W/S/A/D):") ;
        scanf(" %c",&move) ;

        if(move=='W'|| move=='w'){
       if(PLAYERrow>0)
        PLAYERrow-- ; }

    else if(move=='S'|| move=='s'){
       if(PLAYERrow<SIZE-1)
        PLAYERrow++ ;}

        else if(move=='A'|| move=='a'){
       if(PLAYERcol>0)
        PLAYERcol-- ; }

 else if(move=='D'|| move=='d'){
       if(PLAYERcol<SIZE-1)
    PLAYERcol++ ;}
    else{
        printf("Invalid move!");
        continue;
    }

    visited[PLAYERrow][PLAYERcol]=1;

       if (grid[PLAYERrow][PLAYERcol]== WUMPUS ){
        printf("Oh no! You stepped on the Wumpus. Game Over.\n :(") ;
        break ;}

         if (grid[PLAYERrow][PLAYERcol] == PITS ){
        printf("Oops! You fell into a pit. Game Over.\n:(") ;
        break ;}

        if (grid[PLAYERrow][PLAYERcol] == TREASURE ){
        printf("Congratulation!You found the treasure!:)\n") ;
        break ;}
}
   printf("\nDo you want to play again?\nPress R tO restart and E to exit!");
    scanf(" %c",&playagain);
  }
     return 0 ;
  }





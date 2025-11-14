
#ifndef GAME_H
#define GAME_H
#define TRUE 1
#define FALSE 0

void gameLoop(const char* filename);
int checkMove(int** mapChar, int* playerRow, int* playerCol, char direction, int rows, int cols);
void triggerTrap(int** mapChar, int rows, int cols);
int flood(int** mapChar, int rows, int cols);
int** copyMap(int** src, int rows, int cols);
void freeMap(int** map, int rows);

#endif
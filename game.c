#include "game.h"
#include "display.h"
#include "fileio.h"
#include "terminal.h"
#include "linkedlist.h"
#include <stdio.h>
#include <stdlib.h>


void gameLoop(const char* filename) {
    int done = FALSE, rows, cols, i, j, playerRow, playerCol, playerResult, waterResult;
    char input;
    Node* last;
    int** prevMap;

    int** mapChar = readFile(filename, &rows, &cols, &playerRow, &playerCol);
    LinkedList* list = createList();

    if (mapChar == NULL) {
        fprintf(stderr, "Error: failed to load map.\n");
    }
    else {
        insertEnd(list, copyMap(mapChar, rows, cols));

        do {
            gameDisplay(mapChar, rows, cols);

            disableBuffer();
            scanf(" %c", &input);
            enableBuffer();

            switch (input) {
                case 'w': /* move player up */
                case 's': /* move player down */
                case 'a': /* move player left */
                case 'd': /* move player right */
                    playerResult = checkMove(mapChar, &playerRow, &playerCol, input, rows, cols);

                    if (playerResult != 0) { /* if valid move */
                        waterResult = flood(mapChar, rows, cols); /* perform flood if possible */

                        insertEnd(list, copyMap(mapChar, rows, cols));
                    }

                    if (playerResult == 3) { /* reached goal */
                        done = TRUE;
                        gameDisplay(mapChar, rows, cols);
                        printf("\nYou reached the goal. You win!\n");
                    }
                    else if (waterResult == 1 || playerResult == 2) { /* touched water */
                        done = TRUE;
                        gameDisplay(mapChar, rows, cols);
                        printf("\nYou drowned!\n");
                    }
                    break;

                case 'u': /* undo move */
                    if (getSize(list) > 1) { /* must have at least 2 maps to undo */
                        last = removeEnd(list); /* removes the last node in the list */
                        freeMap(last->data, rows); /* frees the map inside the node */
                        free(last); /* frees the node itself */

                        prevMap = (int**) list->tail->data;
                        mapChar = copyMap(prevMap, rows, cols);

                        for (i = 0; i < rows; i++) {
                            for (j = 0; j < cols; j++) {
                                if (mapChar[i][j] == 5) {
                                    playerRow = i;
                                    playerCol = j;
                                }
                            }
                        }
                    }
                    break;
                case 'x': /* exit game */
                    printf("Exiting game...\n");
                    done = TRUE;
                    break;
                default:
                    printf("Invalid move.\n");
                    break;
            }

        } while (!done);

        for (i = 0; i < rows; i++) free(mapChar[i]);
        free(mapChar);
        freeList(list);
    }
}


int checkMove(int** mapChar, int* playerRow, int* playerCol, char direction, int rows, int cols) {
    int result = 0; /* invalid move */
    int newRow = *playerRow;
    int newCol = *playerCol;

    switch (direction) {
        case 'w': 
            newRow--; 
            break;
        case 's': 
            newRow++; 
            break;
        case 'a':
            newCol--; 
            break;
        case 'd':
            newCol++; 
            break;
    }

    if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) { /* checks if position is inside the border */
        switch (mapChar[newRow][newCol]) {
            case 0: /* empty space */
                mapChar[*playerRow][*playerCol] = 0; /* move player */
                mapChar[newRow][newCol] = 5;

                *playerRow = newRow; /* update player position */
                *playerCol = newCol;
                result = 1; /* valid move */
                break;
            case 2: /* water */
                mapChar[*playerRow][*playerCol] = 0; /* move player */
                mapChar[newRow][newCol] = 5;

                *playerRow = newRow; /* update player position */
                *playerCol = newCol;
                
                result = 2; /* lose game */
                break;
            case 4: /* trap */
                mapChar[*playerRow][*playerCol] = 0; /* move player */
                mapChar[newRow][newCol] = 5;

                *playerRow = newRow; /* update player position */
                *playerCol = newCol;

                triggerTrap(mapChar, rows, cols);
                result = 1; /* valid move */
                break;
            case 6: /* goal */
                mapChar[*playerRow][*playerCol] = 0; /* move player */
                mapChar[newRow][newCol] = 5;

                *playerRow = newRow; /* update player position */
                *playerCol = newCol;
                
                result = 3; /* win game */
                break;
        }
    }

    return result;
}


void triggerTrap(int** mapChar, int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (mapChar[i][j] == 3) {
                mapChar[i][j] = 0; /* Remove trapdoors */
            }
        }
    }
}


int flood(int** mapChar, int rows, int cols) {
    int i, j, result = 0;
    int newRow, newCol;

    int** nextMap = malloc(rows * sizeof(int*));
    for (i = 0; i < rows; i++) {
        nextMap[i] = malloc(cols * sizeof(int));
        for (j = 0; j < cols; j++) {
            nextMap[i][j] = mapChar[i][j];  /* makes a copy of the current map */
        }
    }   

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (mapChar[i][j] == 2) { /* current water cell */
                newRow = i + 1;
                newCol = j;

                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) { /* bounds check */
                    if (mapChar[newRow][newCol] == 0 || mapChar[newRow][newCol] == 6) {
                        nextMap[newRow][newCol] = 2; /* spread water */
                    }
                    else if (mapChar[newRow][newCol] == 5) {
                        result = 1; /* player dies */
                    }
                }

                newRow = i - 1;
                newCol = j;

                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) { /* bounds check */
                    if (mapChar[newRow][newCol] == 0 || mapChar[newRow][newCol] == 6) {
                        nextMap[newRow][newCol] = 2; /* spread water */
                    }
                    else if (mapChar[newRow][newCol] == 5) {
                        result = 1; /* player dies */
                    }
                }

                newRow = i;
                newCol = j + 1;

                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) { /* bounds check */
                    if (mapChar[newRow][newCol] == 0 || mapChar[newRow][newCol] == 6) {
                        nextMap[newRow][newCol] = 2; /* spread water */
                    }
                    else if (mapChar[newRow][newCol] == 5) {
                        result = 1; /* player dies */
                    }
                }

                newRow = i;
                newCol = j - 1;

                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) { /* bounds check */
                    if (mapChar[newRow][newCol] == 0 || mapChar[newRow][newCol] == 6) {
                        nextMap[newRow][newCol] = 2; /* spread water */
                    }
                    else if (mapChar[newRow][newCol] == 5) {
                        result = 1; /* player dies */
                    }
                }
            }
        }
    }

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            mapChar[i][j] = nextMap[i][j]; /* updates to the new map */
        }
        free(nextMap[i]); 
    }
    free(nextMap);

    return result;
}


int** copyMap(int** src, int rows, int cols) {
    int i, j;
    int** dest = malloc(rows * sizeof(int*));

    for (i = 0; i < rows; i++) {
        dest[i] = malloc(cols * sizeof(int));
        for (j = 0; j < cols; j++) {
            dest[i][j] = src[i][j];
        }
    }
    return dest;
}


void freeMap(int** map, int rows) {
    int i;
    for (i = 0; i < rows; i++) {
        free(map[i]);
    }
    free(map);
}

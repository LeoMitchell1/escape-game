#include "fileio.h"
#include <stdio.h>
#include <stdlib.h>

int** readFile(const char* filename, int* rows, int* cols, int* playerRow, int* playerCol) {

    FILE* filePointer;
    int** mapChar = NULL;
    filePointer = fopen(filename, "r");
    
    if (filePointer == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
    }
    else {
        int i, j;

        fscanf(filePointer, "%d %d", rows, cols); /* read and assign the rows and columns from top of the file */

        mapChar = (int**) malloc(*rows * sizeof(int*)); /* create 2D array */

        for (i = 0; i < *rows; i++) {
            mapChar[i] = (int*) malloc(*cols * sizeof(int));
        }

        /* read and assign values to array */
        for (i = 0; i < *rows; i++) { 
            for (j = 0; j < *cols; j++) {
                fscanf(filePointer, "%d", &mapChar[i][j]);
                if (mapChar[i][j] == 5) {
                    *playerRow = i;
                    *playerCol = j;
                }
            }
        }

        if (ferror(filePointer)) {
            perror("Error reading from file\n");
        }
    }
    
    if (filePointer != NULL) {
        fclose(filePointer);
    }

    return mapChar;
}
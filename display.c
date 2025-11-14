#include "display.h"
#include "color.h"
#include <stdio.h>
#include <stdlib.h>

void gameDisplay(int** mapChar, int rows, int cols) {
    int i, j;

    system("clear"); /* clears the terminal */

    for (j = 0; j < cols + 2; j++) {  /* print top border */
        printf("*");
    }
    printf("\n");

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (j == 0 ) {
                printf("*"); /* print left border */
            }

            switch (mapChar[i][j]) {
                case 0: /* empty Space */
                    printf(" ");
                    break;
                case 1: /* wall */
                    printf("O");
                    break;
                case 2: /* water */
                    setBackground("blue");
                    printf("~");
                    setBackground("reset");
                    break;
                case 3: /* trapdoor */
                    printf("X");
                    break;
                case 4: /* trap */
                    setBackground("red");
                    printf("@");
                    setBackground("reset");
                    break;
                case 5: /* player */
                    printf("P");
                    break;
                case 6: /* goal */
                    setBackground("green");
                    printf("G");
                    setBackground("reset");
                    break;
                default:
                    perror("Error displaying map character");
                    break;                 
            }

            if (j == cols - 1) {
                printf("*\n"); /* print right border */
            }
        }
    }

    for (j = 0; j < cols + 2; j++) {   /* print bottom border */
        printf("*");
    }
    printf("\n");

    printf("Press 'w' to move UP \n");
    printf("Press 's' to move DOWN \n");
    printf("Press 'a' to move LEFT \n");
    printf("Press 'd' to move RIGHT \n");
    printf("Press 'u' to UNDO \n");
    printf("Press 'x' to EXIT\n");
}
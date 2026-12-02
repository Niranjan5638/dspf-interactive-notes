/* 1.12  Two-dimensional arrays are stored row by row (row-major order). */
#include <stdio.h>

int main(void)
{
    int m[3][4] = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10, 11, 12}
    };

    /* Walk the array as a flat sequence of 12 integers. */
    int *flat = &m[0][0];
    printf("flat order: ");
    for (int i = 0; i < 12; i++)
        printf("%d ", flat[i]);
    printf("\n");

    /* The offset of m[r][c] in a 3x4 array is (r*4 + c) elements. */
    printf("\nm[1][2] value %d, offset %ld bytes\n",
           m[1][2], (long)((char *)&m[1][2] - (char *)&m[0][0]));
    printf("expected offset (1*4 + 2) * sizeof(int) = %d bytes\n", (1 * 4 + 2) * (int)sizeof(int));

    /* Printing the matrix by rows is what makes it look like a matrix. */
    printf("\n");
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++)
            printf("%4d", m[r][c]);
        printf("\n");
    }

    return 0;
}

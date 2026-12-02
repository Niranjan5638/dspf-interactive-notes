/* 1.4  Reading input with scanf and writing output with printf. */
#include <stdio.h>

int main(void)
{
    int   n = 0;
    float marks[50];
    float sum = 0.0f;

    printf("How many marks? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 50) {
        printf("Expected a count between 1 and 50.\n");
        return 1;
    }

    printf("Enter %d marks separated by spaces: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%f", &marks[i]) != 1) {
            printf("Could not read mark %d.\n", i + 1);
            return 1;
        }
        sum += marks[i];
    }

    printf("Count   : %d\n", n);
    printf("Sum     : %.2f\n", sum);
    printf("Average : %.2f\n", sum / n);

    return 0;
}

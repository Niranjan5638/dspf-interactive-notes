/* 1.7  A run-time error that a compiler cannot catch, and its fix. */
#include <stdio.h>

/* Wrong version (do not copy):
 *     int average(int total, int count) { return total / count; }
 * average(0, 0) divides by zero. The compiler accepts it; the program
 * crashes or, worse, returns nonsense.
 */

int average(int total, int count)
{
    if (count == 0) {
        fprintf(stderr, "average: count must be positive\n");
        return 0;                       /* a defined, documented answer */
    }
    return total / count;
}

int main(void)
{
    printf("average(30, 4) = %d\n", average(30, 4));
    printf("average(30, 0) = %d\n", average(30, 0));   /* guarded */
    return 0;
}

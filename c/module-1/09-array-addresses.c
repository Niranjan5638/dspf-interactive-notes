/* 1.10  Array storage: contiguous cells, and indexing as pointer arithmetic. */
#include <stdio.h>

int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};

    printf("element  value  offset from &a[0]\n");
    for (int i = 0; i < 5; i++) {
        long offset = (long)((char *)&a[i] - (char *)&a[0]);
        printf("a[%d]     %5d  %ld bytes\n", i, a[i], offset);
    }

    /* a[i] is defined to mean *(a + i). */
    printf("\n*(a + 3)   = %d\n", *(a + 3));
    printf("a[3]       = %d\n", a[3]);
    printf("3[a]       = %d  (legal, and a good way to remember the rule)\n", 3[a]);

    /* There is no bounds checking. Reading past the end is undefined. */
    printf("sizeof a   = %zu bytes, so %zu elements\n", sizeof a, sizeof a / sizeof a[0]);

    return 0;
}

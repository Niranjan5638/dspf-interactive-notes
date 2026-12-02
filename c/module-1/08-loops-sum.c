/* 1.9  The three loops, and a loop invariant checked by assertion. */
#include <stdio.h>
#include <assert.h>

int main(void)
{
    int n = 5, sum = 0;

    for (int i = 1; i <= n; i++)        /* for: known number of turns */
        sum += i;
    printf("for   : 1+...+%d = %d\n", n, sum);

    int k = 1, sum2 = 0;
    while (k <= n) {                    /* while: test before the body */
        sum2 += k;
        k++;
    }
    printf("while : 1+...+%d = %d\n", n, sum2);

    int j = 1, sum3 = 0;
    do {                                /* do-while: body runs once */
        sum3 += j;
        j++;
    } while (j <= n);
    printf("do    : 1+...+%d = %d\n", n, sum3);

    /* Loop invariant: after i turns, sum == i*(i+1)/2. */
    int s = 0;
    for (int i = 1; i <= n; i++) {
        s += i;
        assert(s == i * (i + 1) / 2);
    }
    printf("invariant held for every i from 1 to %d\n", n);
    printf("final s = %d\n", s);

    return 0;
}

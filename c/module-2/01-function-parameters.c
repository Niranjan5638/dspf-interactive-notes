/* 2.3  Call by value versus call by address. */
#include <stdio.h>

/* value: the caller's variable cannot be changed */
void swapByValue(int a, int b)
{
    int t = a; a = b; b = t;      /* swaps the copies only */
}

/* address: the callee writes through the caller's pointers */
void swapByAddress(int *a, int *b)
{
    int t = *a; *a = *b; *b = t;
}

int main(void)
{
    int x = 10, y = 20;

    swapByValue(x, y);
    printf("after swapByValue  : x = %d, y = %d\n", x, y);

    swapByAddress(&x, &y);
    printf("after swapByAddress: x = %d, y = %d\n", x, y);

    return 0;
}

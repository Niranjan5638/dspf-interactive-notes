/* 1.3  Data types and how many bytes each occupies. */
#include <stdio.h>

int main(void)
{
    /* sizeof yields a value of type size_t; print it with %zu. */
    printf("char        : %zu byte\n",  sizeof(char));
    printf("short       : %zu bytes\n", sizeof(short));
    printf("int         : %zu bytes\n", sizeof(int));
    printf("long        : %zu bytes\n", sizeof(long));
    printf("long long   : %zu bytes\n", sizeof(long long));
    printf("float       : %zu bytes\n", sizeof(float));
    printf("double      : %zu bytes\n", sizeof(double));
    printf("pointer     : %zu bytes\n", sizeof(void *));

    /* The range of int follows from its width: 2^31 - 1 is the largest.
       limits.h states it portably, so never hard-code the number. */
    printf("INT_MAX     : %d\n", 2147483647);

    /* Adding one to INT_MAX is undefined behaviour: the result is not a
       number you may rely on. Compute in a wider type instead. */
    int big = 2147483647;
    printf("as long long: %lld  (int would overflow here)\n", (long long)big + 1);

    return 0;
}

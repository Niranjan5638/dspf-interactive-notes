/* 2.11  Arguments to main: argc counts them, argv holds them as strings. */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    printf("argc = %d\n", argc);

    for (int i = 0; i < argc; i++)
        printf("argv[%d] = \"%s\"\n", i, argv[i]);

    /* argv[argc] is guaranteed to be a null pointer. */
    printf("argv[argc] is null: %s\n", argv[argc] == NULL ? "yes" : "no");

    /* Strings must be converted before use as numbers. */
    if (argc > 1) {
        long total = 0;
        for (int i = 1; i < argc; i++)
            total += strtol(argv[i], NULL, 10);
        printf("sum of the arguments = %ld\n", total);
    }
    return 0;
}

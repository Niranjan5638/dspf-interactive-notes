/* 2.8  malloc, calloc, realloc and free, with the two classic bugs guarded. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n = 5;

    int *a = malloc((size_t)n * sizeof *a);      /* uninitialised block */
    if (a == NULL) { fprintf(stderr, "out of memory\n"); return 1; }
    for (int i = 0; i < n; i++) a[i] = i * i;
    printf("malloc : ");
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");

    int *b = calloc((size_t)n, sizeof *b);       /* zeroed block */
    if (b == NULL) { free(a); return 1; }
    printf("calloc : ");
    for (int i = 0; i < n; i++) printf("%d ", b[i]);
    printf("\n");

    int *bigger = realloc(a, (size_t)(n * 2) * sizeof *bigger);
    if (bigger == NULL) { free(a); free(b); return 1; }  /* a still valid */
    a = bigger;                                   /* only now overwrite */
    for (int i = n; i < n * 2; i++) a[i] = i * i;
    printf("realloc: ");
    for (int i = 0; i < n * 2; i++) printf("%d ", a[i]);
    printf("\n");

    free(a);
    a = NULL;                                     /* no dangling pointer */
    free(b);
    b = NULL;
    printf("freed both blocks\n");
    return 0;
}

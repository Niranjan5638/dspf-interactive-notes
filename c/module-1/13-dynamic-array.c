/* 1.14  A dynamic array: grow by doubling, and why that is amortised O(1). */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int   *data;
    size_t length;
    size_t capacity;
} IntArray;

static int grow(IntArray *a)
{
    size_t newCap = a->capacity ? a->capacity * 2 : 1;
    int *bigger = realloc(a->data, newCap * sizeof *bigger);
    if (bigger == NULL)
        return 0;                        /* leave the old block intact */
    a->data = bigger;
    a->capacity = newCap;
    printf("  grew to capacity %zu\n", a->capacity);
    return 1;
}

static int push(IntArray *a, int value)
{
    if (a->length == a->capacity && !grow(a))
        return 0;
    a->data[a->length++] = value;
    return 1;
}

int main(void)
{
    IntArray a = {NULL, 0, 0};

    for (int i = 1; i <= 9; i++) {
        printf("push %d\n", i);
        if (!push(&a, i)) { printf("out of memory\n"); break; }
    }

    printf("\ncontents:");
    for (size_t i = 0; i < a.length; i++)
        printf(" %d", a.data[i]);
    printf("\nlength %zu, capacity %zu\n", a.length, a.capacity);

    free(a.data);        /* exactly one free for exactly one allocation */
    a.data = NULL;       /* leaves no dangling pointer behind           */
    return 0;
}

/* 1.11  Insertion and deletion in an array: the shifting cost. */
#include <stdio.h>

#define CAPACITY 8

/* Insert value at position pos; returns the new length, or -1 on failure. */
int insertAt(int a[], int n, int pos, int value)
{
    if (n == CAPACITY || pos < 0 || pos > n)
        return -1;
    for (int i = n; i > pos; i--)     /* shift right, from the end */
        a[i] = a[i - 1];
    a[pos] = value;
    return n + 1;
}

/* Delete the element at position pos; returns the new length. */
int deleteAt(int a[], int n, int pos)
{
    if (pos < 0 || pos >= n)
        return n;
    for (int i = pos; i < n - 1; i++) /* shift left to close the gap */
        a[i] = a[i + 1];
    return n - 1;
}

void print(const int a[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

int main(void)
{
    int a[CAPACITY] = {12, 25, 37, 48};
    int n = 4;

    printf("start      : "); print(a, n);

    n = insertAt(a, n, 2, 31);        /* 3 elements moved */
    printf("insert 31  : "); print(a, n);

    n = insertAt(a, n, 0, 5);         /* 5 elements moved */
    printf("insert 5   : "); print(a, n);

    n = deleteAt(a, n, 3);            /* 3 elements moved */
    printf("delete [3] : "); print(a, n);

    printf("\nInserting at position 0 moves all %d elements: O(n).\n", n);
    printf("Appending at the end moves none: O(1).\n");

    return 0;
}

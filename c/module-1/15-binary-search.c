/* 1.15b  Binary search on a sorted array: halve the range each step, O(log n). */
#include <stdio.h>
#include <stddef.h>

/* Precondition: a[0] <= a[1] <= ... <= a[n-1]. */
int binarySearch(const int a[], size_t n, int key)
{
    size_t low = 0, high = n;          /* search in [low, high) */

    while (low < high) {
        size_t mid = low + (high - low) / 2;   /* no overflow */
        if (a[mid] == key) return (int)mid;
        if (a[mid] <  key) low  = mid + 1;
        else               high = mid;
    }
    return -1;
}

int main(void)
{
    int a[] = {3, 7, 11, 19, 24, 31, 42, 56, 68, 71, 88, 94};
    size_t n = sizeof a / sizeof a[0];

    printf("array:");
    for (size_t i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n\n");

    int keys[] = {3, 68, 94, 50};
    for (size_t k = 0; k < sizeof keys / sizeof keys[0]; k++) {
        int pos = binarySearch(a, n, keys[k]);
        if (pos >= 0) printf("key %2d found at index %d\n", keys[k], pos);
        else          printf("key %2d not present (after at most 4 comparisons)\n", keys[k]);
    }

    /* Growth: n elements need at most ceil(log2(n+1)) comparisons. */
    printf("\n12 elements: at most 4 comparisons instead of 12.\n");
    return 0;
}

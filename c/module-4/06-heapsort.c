/* 4.31  Heapsort: build a max-heap, then repeatedly move the maximum to the end. */
#include <stdio.h>

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

static void siftDown(int a[], int n, int i)
{
    while (1) {
        int largest = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] > a[largest]) largest = l;
        if (r < n && a[r] > a[largest]) largest = r;
        if (largest == i) return;
        swap(&a[i], &a[largest]);
        i = largest;
    }
}

void heapsort(int a[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--) siftDown(a, n, i);   /* build heap */

    for (int end = n - 1; end > 0; end--) {
        swap(&a[0], &a[end]);          /* maximum goes to its final place */
        siftDown(a, end, 0);           /* restore the heap on the rest */
    }
}

int main(void)
{
    int a[] = {12, 11, 13, 5, 6, 7, 3, 1};
    int n = (int)(sizeof a / sizeof a[0]);

    printf("before:");
    for (int i = 0; i < n; i++) printf(" %d", a[i]);

    heapsort(a, n);

    printf("\nafter :");
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\nO(n log n) time, O(1) extra space, not stable\n");
    return 0;
}

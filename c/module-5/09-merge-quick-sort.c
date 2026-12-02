/* 5.28-5.29  Merge sort and quick sort on the same data. */
#include <stdio.h>
#include <stdlib.h>

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

static void merge(int a[], int lo, int mid, int hi, int tmp[])
{
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi)  tmp[k++] = a[j++];
    for (i = lo; i < hi; i++) a[i] = tmp[i];
}

static void mergeSortRange(int a[], int lo, int hi, int tmp[])
{
    if (hi - lo < 2) return;
    int mid = lo + (hi - lo) / 2;
    mergeSortRange(a, lo, mid, tmp);
    mergeSortRange(a, mid, hi, tmp);
    merge(a, lo, mid, hi, tmp);
}

int mergeSort(int a[], int n)
{
    int *tmp = malloc((size_t)n * sizeof *tmp);
    if (tmp == NULL) return 0;
    mergeSortRange(a, 0, n, tmp);
    free(tmp);
    return 1;
}

static int partition(int a[], int lo, int hi)
{
    int pivot = a[hi - 1];            /* last element as pivot */
    int i = lo;
    for (int j = lo; j < hi - 1; j++)
        if (a[j] < pivot) { swap(&a[i], &a[j]); i++; }
    swap(&a[i], &a[hi - 1]);          /* pivot into its final place */
    return i;
}

void quickSort(int a[], int lo, int hi)
{
    if (hi - lo < 2) return;
    int p = partition(a, lo, hi);
    quickSort(a, lo, p);
    quickSort(a, p + 1, hi);
}

static void show(const char *label, const int a[], int n)
{
    printf("%-8s:", label);
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");
}

int main(void)
{
    int base[] = {38, 27, 43, 3, 9, 82, 10};
    int n = (int)(sizeof base / sizeof base[0]);

    int a[7], b[7];
    for (int i = 0; i < n; i++) { a[i] = base[i]; b[i] = base[i]; }

    show("input", base, n);
    mergeSort(a, n);   show("merge", a, n);
    quickSort(b, 0, n); show("quick", b, n);
    return 0;
}

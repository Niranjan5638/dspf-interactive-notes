/* 5.27  Bubble, selection and insertion sort on the same data. */
#include <stdio.h>

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

void bubbleSort(int a[], int n)
{
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int i = 0; i < n - 1 - pass; i++)
            if (a[i] > a[i + 1]) { swap(&a[i], &a[i + 1]); swapped = 1; }
        if (!swapped) break;              /* already sorted: O(n) best case */
    }
}

void selectionSort(int a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[min]) min = j;
        if (min != i) swap(&a[i], &a[min]);   /* one swap per pass */
    }
}

void insertionSort(int a[], int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

static void show(const char *label, const int a[], int n)
{
    printf("%-10s:", label);
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");
}

int main(void)
{
    int base[] = {5, 2, 9, 1, 5, 6};
    int n = (int)(sizeof base / sizeof base[0]);

    int a[6], b[6], c[6];
    for (int i = 0; i < n; i++) { a[i] = base[i]; b[i] = base[i]; c[i] = base[i]; }

    show("input", base, n);
    bubbleSort(a, n);    show("bubble", a, n);
    selectionSort(b, n); show("selection", b, n);
    insertionSort(c, n); show("insertion", c, n);
    return 0;
}

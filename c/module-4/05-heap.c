/* 4.27-4.30  A max-heap in an array: insert, heapify, delete-max, build-heap. */
#include <stdio.h>
#include <stdbool.h>

#define CAPACITY 16

typedef struct { int items[CAPACITY]; int size; } Heap;

void init(Heap *h) { h->size = 0; }
static int parent(int i) { return (i - 1) / 2; }
static int left(int i)   { return 2 * i + 1; }
static int right(int i)  { return 2 * i + 2; }

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

/* Restore the heap property in the subtree rooted at i. */
void heapify(Heap *h, int i)
{
    int largest = i, l = left(i), r = right(i);
    if (l < h->size && h->items[l] > h->items[largest]) largest = l;
    if (r < h->size && h->items[r] > h->items[largest]) largest = r;
    if (largest != i) {
        swap(&h->items[i], &h->items[largest]);
        heapify(h, largest);
    }
}

bool insert(Heap *h, int value)
{
    if (h->size == CAPACITY) return false;
    int i = h->size++;
    h->items[i] = value;
    while (i > 0 && h->items[parent(i)] < h->items[i]) {   /* sift up */
        swap(&h->items[i], &h->items[parent(i)]);
        i = parent(i);
    }
    return true;
}

bool deleteMax(Heap *h, int *out)
{
    if (h->size == 0) return false;
    *out = h->items[0];
    h->items[0] = h->items[--h->size];        /* last element to the root */
    heapify(h, 0);                            /* sift down */
    return true;
}

void buildHeap(Heap *h)
{
    for (int i = h->size / 2 - 1; i >= 0; i--) heapify(h, i);
}

void print(const Heap *h)
{
    for (int i = 0; i < h->size; i++) printf("%d ", h->items[i]);
    printf("\n");
}

int main(void)
{
    Heap h; init(&h);
    int data[] = {4, 10, 3, 5, 1, 9, 8};
    for (int i = 0; i < 7; i++) insert(&h, data[i]);
    printf("after inserts : "); print(&h);

    int v;
    printf("deleteMax     : %d\n", deleteMax(&h, &v) ? v : -1);
    printf("heap now      : "); print(&h);

    Heap b; init(&b);
    for (int i = 0; i < 7; i++) b.items[i] = data[i];
    b.size = 7;
    buildHeap(&b);                            /* O(n), not O(n log n) */
    printf("buildHeap     : "); print(&b);
    return 0;
}

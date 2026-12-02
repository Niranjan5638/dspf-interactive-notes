/* 3.18  k stacks sharing one array, with a free list linking empty slots. */
#include <stdio.h>
#include <stdbool.h>

#define N 12      /* total slots */
#define K 3       /* number of stacks */

static int arr[N];
static int top[K];
static int next[N];
static int freeTop;

void init(void)
{
    for (int i = 0; i < K; i++) top[i] = -1;
    freeTop = 0;
    for (int i = 0; i < N - 1; i++) next[i] = i + 1;
    next[N - 1] = -1;
}

bool push(int stackNo, int value)
{
    if (freeTop == -1) return false;      /* no free slot anywhere */
    int slot = freeTop;
    freeTop = next[slot];
    arr[slot] = value;
    next[slot] = top[stackNo];            /* link to the old top */
    top[stackNo] = slot;
    return true;
}

bool pop(int stackNo, int *out)
{
    if (top[stackNo] == -1) return false;
    int slot = top[stackNo];
    *out = arr[slot];
    top[stackNo] = next[slot];
    next[slot] = freeTop;                 /* return the slot to the free list */
    freeTop = slot;
    return true;
}

int main(void)
{
    init();
    for (int i = 0; i < 5; i++) push(0, i + 1);
    for (int i = 0; i < 4; i++) push(1, 100 + i);
    for (int i = 0; i < 3; i++) push(2, 200 + i);

    printf("push into a full array -> %s\n", push(0, 99) ? "ok" : "overflow");

    for (int s = 0; s < K; s++) {
        int v;
        printf("stack %d:", s);
        while (pop(s, &v)) printf(" %d", v);
        printf("\n");
    }
    return 0;
}

/* 3.18  Two stacks in one array, growing towards each other. */
#include <stdio.h>
#include <stdbool.h>

#define CAPACITY 10

typedef struct { int items[CAPACITY]; int top1, top2; } TwoStacks;

void init(TwoStacks *t) { t->top1 = -1; t->top2 = CAPACITY; }
bool isFull(const TwoStacks *t) { return t->top1 + 1 == t->top2; }

bool push1(TwoStacks *t, int v)
{
    if (isFull(t)) return false;
    t->items[++t->top1] = v;
    return true;
}

bool push2(TwoStacks *t, int v)
{
    if (isFull(t)) return false;
    t->items[--t->top2] = v;
    return true;
}

bool pop1(TwoStacks *t, int *out)
{
    if (t->top1 < 0) return false;
    *out = t->items[t->top1--];
    return true;
}

bool pop2(TwoStacks *t, int *out)
{
    if (t->top2 == CAPACITY) return false;
    *out = t->items[t->top2++];
    return true;
}

int main(void)
{
    TwoStacks t; int v;
    init(&t);

    for (int i = 1; i <= 6; i++) push1(&t, i);        /* 1..6 */
    for (int i = 1; i <= 4; i++) push2(&t, 100 + i);  /* 101..104 */

    printf("top1 at %d, top2 at %d, full: %s\n",
           t.top1, t.top2, isFull(&t) ? "yes" : "no");
    printf("push1 again -> %s\n", push1(&t, 7) ? "ok" : "overflow");

    printf("stack 1:");
    while (pop1(&t, &v)) printf(" %d", v);
    printf("\nstack 2:");
    while (pop2(&t, &v)) printf(" %d", v);
    printf("\n");
    return 0;
}

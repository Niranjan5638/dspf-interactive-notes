/* 3.13  A circular array queue: head, tail, wrap-around, full/empty test. */
#include <stdio.h>
#include <stdbool.h>

#define CAPACITY 5

typedef struct { int items[CAPACITY]; int head, tail, count; } Queue;

void init(Queue *q) { q->head = q->tail = q->count = 0; }
bool isEmpty(const Queue *q) { return q->count == 0; }
bool isFull(const Queue *q)  { return q->count == CAPACITY; }

bool enqueue(Queue *q, int value)
{
    if (isFull(q)) return false;
    q->items[q->tail] = value;
    q->tail = (q->tail + 1) % CAPACITY;   /* wrap around */
    q->count++;
    return true;
}

bool dequeue(Queue *q, int *out)
{
    if (isEmpty(q)) return false;
    *out = q->items[q->head];
    q->head = (q->head + 1) % CAPACITY;
    q->count--;
    return true;
}

int main(void)
{
    Queue q; int v;
    init(&q);

    for (int i = 1; i <= 5; i++)
        printf("enqueue %d -> %s\n", i, enqueue(&q, i) ? "ok" : "full");

    dequeue(&q, &v); printf("dequeue -> %d\n", v);
    dequeue(&q, &v); printf("dequeue -> %d\n", v);

    enqueue(&q, 6); enqueue(&q, 7);
    printf("after wrap, contents:");
    while (dequeue(&q, &v)) printf(" %d", v);
    printf("\n");
    return 0;
}

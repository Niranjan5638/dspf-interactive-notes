/* 3.9  A stack in an array: push, pop, peek, overflow and underflow. */
#include <stdio.h>
#include <stdbool.h>

#define CAPACITY 4

typedef struct { int items[CAPACITY]; int top; } Stack;

void init(Stack *s)          { s->top = -1; }
bool isEmpty(const Stack *s) { return s->top == -1; }
bool isFull(const Stack *s)  { return s->top == CAPACITY - 1; }

bool push(Stack *s, int value)
{
    if (isFull(s)) return false;          /* overflow */
    s->items[++s->top] = value;
    return true;
}

bool pop(Stack *s, int *out)
{
    if (isEmpty(s)) return false;         /* underflow */
    *out = s->items[s->top--];
    return true;
}

bool peek(const Stack *s, int *out)
{
    if (isEmpty(s)) return false;
    *out = s->items[s->top];
    return true;
}

int main(void)
{
    Stack s; int v;
    init(&s);

    for (int i = 1; i <= 5; i++)
        printf("push %d -> %s\n", i, push(&s, i) ? "ok" : "overflow");

    peek(&s, &v); printf("peek   -> %d\n", v);

    while (pop(&s, &v)) printf("pop    -> %d\n", v);
    printf("pop on empty -> %s\n", pop(&s, &v) ? "ok" : "underflow");
    return 0;
}

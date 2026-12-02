/* 3.9  A stack as a linked list: no fixed capacity, no copying on growth. */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node { int value; struct Node *next; } Node;

typedef struct { Node *top; int size; } Stack;

bool push(Stack *s, int value)
{
    Node *n = malloc(sizeof *n);
    if (n == NULL) return false;
    n->value = value;
    n->next  = s->top;
    s->top   = n;
    s->size++;
    return true;
}

bool pop(Stack *s, int *out)
{
    if (s->top == NULL) return false;
    Node *old = s->top;
    *out = old->value;
    s->top = old->next;
    s->size--;
    free(old);
    return true;
}

int main(void)
{
    Stack s = {NULL, 0};
    int v;
    for (int i = 10; i <= 30; i += 10) push(&s, i);
    printf("size %d\n", s.size);
    while (pop(&s, &v)) printf("pop %d\n", v);
    printf("size %d, empty %s\n", s.size, s.top == NULL ? "yes" : "no");
    return 0;
}

/* 3.14-3.16  Singly linked list: insert, search, delete, traverse, free. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int key; struct Node *next; } Node;

/* Insert at the front: O(1). */
Node *insertFront(Node *head, int key)
{
    Node *n = malloc(sizeof *n);
    if (n == NULL) return head;
    n->key = key;
    n->next = head;
    return n;
}

/* Search: O(n). Returns the node or NULL. */
Node *search(Node *head, int key)
{
    for (Node *p = head; p != NULL; p = p->next)
        if (p->key == key) return p;
    return NULL;
}

/* Delete the first node holding key: O(n) to find it, O(1) to unlink. */
Node *deleteKey(Node *head, int key)
{
    Node **link = &head;                 /* pointer to the pointer to fix */
    while (*link != NULL && (*link)->key != key)
        link = &(*link)->next;
    if (*link != NULL) {
        Node *dead = *link;
        *link = dead->next;
        free(dead);
    }
    return head;
}

void print(const Node *head)
{
    for (const Node *p = head; p; p = p->next) printf("%d -> ", p->key);
    printf("NULL\n");
}

int main(void)
{
    Node *head = NULL;
    for (int i = 1; i <= 4; i++) head = insertFront(head, i * 10);
    print(head);

    printf("search 20: %s\n", search(head, 20) ? "found" : "absent");
    printf("search 99: %s\n", search(head, 99) ? "found" : "absent");

    head = deleteKey(head, 20);
    print(head);
    head = deleteKey(head, 40);          /* deleting the head */
    print(head);

    while (head) { Node *t = head; head = head->next; free(t); }
    printf("freed\n");
    return 0;
}

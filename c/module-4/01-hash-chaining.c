/* 4.4-4.5  A hash table with separate chaining. */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define M 7                        /* table size, a prime */

typedef struct Entry { int key; int value; struct Entry *next; } Entry;

static Entry *table[M];

static unsigned hash(int key) { return (unsigned)(key < 0 ? -key : key) % M; }

bool put(int key, int value)
{
    unsigned h = hash(key);
    for (Entry *e = table[h]; e; e = e->next)      /* update in place */
        if (e->key == key) { e->value = value; return true; }

    Entry *e = malloc(sizeof *e);                  /* insert at the head */
    if (e == NULL) return false;
    e->key = key; e->value = value; e->next = table[h];
    table[h] = e;
    return true;
}

int *get(int key)
{
    for (Entry *e = table[hash(key)]; e; e = e->next)
        if (e->key == key) return &e->value;
    return NULL;
}

bool removeKey(int key)
{
    Entry **link = &table[hash(key)];
    while (*link && (*link)->key != key) link = &(*link)->next;
    if (*link == NULL) return false;
    Entry *dead = *link;
    *link = dead->next;
    free(dead);
    return true;
}

int main(void)
{
    int keys[] = {10, 22, 31, 4, 15, 28, 17};
    for (int i = 0; i < 7; i++) put(keys[i], keys[i] * 100);

    for (int i = 0; i < M; i++) {
        printf("bucket %d:", i);
        for (Entry *e = table[i]; e; e = e->next)
            printf(" (%d -> %d)", e->key, e->value);
        printf("\n");
    }

    int *v = get(22);
    printf("\nget 22  -> %d\n", v ? *v : -1);
    printf("get 99  -> %s\n", get(99) ? "found" : "absent");
    printf("remove 22 -> %s\n", removeKey(22) ? "ok" : "absent");
    printf("get 22  -> %s\n", get(22) ? "found" : "absent");
    return 0;
}

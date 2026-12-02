/* 4.8  Open addressing with linear probing, including deletion via a tombstone. */
#include <stdio.h>
#include <stdbool.h>

#define M 11

typedef enum { EMPTY, USED, DELETED } State;

typedef struct { int key, value; State state; } Slot;

static Slot table[M];

static unsigned hash(int key) { return (unsigned)(key < 0 ? -key : key) % M; }

bool insert(int key, int value)
{
    for (unsigned i = 0; i < M; i++) {
        unsigned idx = (hash(key) + i) % M;          /* linear probing */
        if (table[idx].state != USED) {
            table[idx].key = key; table[idx].value = value;
            table[idx].state = USED;
            return true;
        }
    }
    return false;                                    /* table full */
}

int *search(int key)
{
    for (unsigned i = 0; i < M; i++) {
        unsigned idx = (hash(key) + i) % M;
        if (table[idx].state == EMPTY) return NULL;  /* stop: never inserted */
        if (table[idx].state == USED && table[idx].key == key)
            return &table[idx].value;
    }
    return NULL;
}

bool removeKey(int key)
{
    for (unsigned i = 0; i < M; i++) {
        unsigned idx = (hash(key) + i) % M;
        if (table[idx].state == EMPTY) return false;
        if (table[idx].state == USED && table[idx].key == key) {
            table[idx].state = DELETED;              /* tombstone, not EMPTY */
            return true;
        }
    }
    return false;
}

int main(void)
{
    int keys[] = {12, 23, 34, 45, 56};
    for (int i = 0; i < 5; i++) insert(keys[i], keys[i] * 10);

    for (int i = 0; i < M; i++)
        printf("slot %2d: %s\n", i,
               table[i].state == USED ? "used" :
               table[i].state == DELETED ? "tombstone" : "empty");

    printf("\nsearch 34 -> %d\n", search(34) ? *search(34) : -1);
    removeKey(23);
    printf("after deleting 23, search 45 -> %d\n", search(45) ? *search(45) : -1);
    printf("search 23 -> %s\n", search(23) ? "found" : "absent");
    return 0;
}

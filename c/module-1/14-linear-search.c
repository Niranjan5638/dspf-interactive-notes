/* 1.15a  Linear search: works on any array, ordered or not, in O(n). */
#include <stdio.h>
#include <stddef.h>

/* Returns the index of key, or -1 if it is absent. */
int linearSearch(const int a[], size_t n, int key)
{
    for (size_t i = 0; i < n; i++)
        if (a[i] == key)
            return (int)i;
    return -1;
}

int main(void)
{
    int a[] = {42, 7, 19, 88, 3, 56, 71};
    size_t n = sizeof a / sizeof a[0];
    int keys[] = {19, 3, 100};

    for (size_t k = 0; k < sizeof keys / sizeof keys[0]; k++) {
        int pos = linearSearch(a, n, keys[k]);
        if (pos >= 0)
            printf("key %3d found at index %d\n", keys[k], pos);
        else
            printf("key %3d not present (all %zu elements compared)\n", keys[k], n);
    }
    return 0;
}

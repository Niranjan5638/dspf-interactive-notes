/* 5.17  Kruskal's minimum spanning tree, with a union-find. */
#include <stdio.h>
#include <stdlib.h>

#define V 5
#define E 7

typedef struct { int u, v, w; } Edge;

static int parent[V];

static int find(int x)
{
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
}

static int unite(int a, int b)
{
    int ra = find(a), rb = find(b);
    if (ra == rb) return 0;            /* same set: would make a cycle */
    parent[ra] = rb;
    return 1;
}

static int byWeight(const void *a, const void *b)
{
    return ((const Edge *)a)->w - ((const Edge *)b)->w;
}

int main(void)
{
    Edge edges[E] = {
        {0,1,4}, {0,2,4}, {1,2,2}, {1,3,5},
        {2,3,5}, {2,4,9}, {3,4,9}
    };
    for (int i = 0; i < V; i++) parent[i] = i;

    qsort(edges, E, sizeof edges[0], byWeight);

    int total = 0, used = 0;
    printf("edges chosen:\n");
    for (int i = 0; i < E && used < V - 1; i++)
        if (unite(edges[i].u, edges[i].v)) {
            printf("  %d-%d  weight %d\n", edges[i].u, edges[i].v, edges[i].w);
            total += edges[i].w;
            used++;
        }
    printf("MST weight = %d with %d edges\n", total, used);
    return 0;
}

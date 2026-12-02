/* 5.5  Adjacency list representation of an undirected graph. */
#include <stdio.h>
#include <stdlib.h>

#define V 5

typedef struct Edge { int to; struct Edge *next; } Edge;

static Edge *adj[V];

static void addEdge(int u, int v)
{
    Edge *e = malloc(sizeof *e);      /* u -> v */
    e->to = v; e->next = adj[u]; adj[u] = e;

    e = malloc(sizeof *e);            /* v -> u, because undirected */
    e->to = u; e->next = adj[v]; adj[v] = e;
}

int main(void)
{
    addEdge(0, 1); addEdge(0, 2); addEdge(1, 3);
    addEdge(2, 3); addEdge(3, 4);

    for (int u = 0; u < V; u++) {
        printf("%d:", u);
        for (Edge *e = adj[u]; e; e = e->next) printf(" -> %d", e->to);
        printf("\n");
    }

    /* The matrix form stores V*V entries; the list stores 2|E|. */
    printf("\nlist: %d entries for |E| = 5 edges\n", 2 * 5);
    printf("matrix: %d entries, mostly zeros\n", V * V);
    return 0;
}

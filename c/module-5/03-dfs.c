/* 5.10-5.11  Depth-first search with arrival and departure times. */
#include <stdio.h>
#include <stdbool.h>

#define V 6

static int adj[V][V] = {
    { 0, 1, 1, 0, 0, 0 },
    { 1, 0, 0, 1, 0, 0 },
    { 1, 0, 0, 1, 1, 0 },
    { 0, 1, 1, 0, 0, 1 },
    { 0, 0, 1, 0, 0, 0 },
    { 0, 0, 0, 1, 0, 0 },
};

static bool seen[V];
static int  arrival[V], departure[V], timer = 0;

static void dfs(int u, int parent)
{
    seen[u] = true;
    arrival[u] = ++timer;
    printf("arrive %d at %d (parent %d)\n", u, arrival[u], parent);

    for (int v = 0; v < V; v++)
        if (adj[u][v] && !seen[v]) dfs(v, u);

    departure[u] = ++timer;
    printf("depart %d at %d\n", u, departure[u]);
}

int main(void)
{
    dfs(0, -1);

    printf("\nvertex  arrival  departure  interval\n");
    for (int v = 0; v < V; v++)
        printf("%6d  %7d  %9d  [%d, %d]\n", v, arrival[v], departure[v],
               arrival[v], departure[v]);

    printf("\nA back edge to an unfinished vertex means a cycle.\n");
    return 0;
}

/* 5.18  Prim's minimum spanning tree, growing one vertex at a time. */
#include <stdio.h>
#include <stdbool.h>

#define V 5
#define INF 1000000

static int weight[V][V] = {
    { 0, 4, 4, 0, 0 },
    { 4, 0, 2, 5, 0 },
    { 4, 2, 0, 5, 9 },
    { 0, 5, 5, 0, 9 },
    { 0, 0, 9, 9, 0 },
};

int main(void)
{
    int dist[V], from[V];
    bool inTree[V] = {false};

    for (int i = 0; i < V; i++) { dist[i] = INF; from[i] = -1; }
    dist[0] = 0;

    int total = 0;
    for (int step = 0; step < V; step++) {
        int u = -1;
        for (int i = 0; i < V; i++)            /* cheapest vertex outside */
            if (!inTree[i] && (u == -1 || dist[i] < dist[u])) u = i;

        inTree[u] = true;
        total += dist[u];
        if (from[u] != -1)
            printf("add edge %d-%d weight %d\n", from[u], u, dist[u]);

        for (int v = 0; v < V; v++)            /* relax the cut */
            if (weight[u][v] && !inTree[v] && weight[u][v] < dist[v]) {
                dist[v] = weight[u][v];
                from[v] = u;
            }
    }
    printf("MST weight = %d\n", total);
    return 0;
}

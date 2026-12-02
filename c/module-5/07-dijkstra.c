/* 5.21  Dijkstra's single-source shortest paths, without a heap (O(V^2)). */
#include <stdio.h>
#include <stdbool.h>

#define V 5
#define INF 1000000

static int weight[V][V] = {
    { 0, 10,  3,  0,  0 },
    { 0,  0,  1,  2,  0 },
    { 0,  4,  0,  8,  2 },
    { 0,  0,  0,  0,  7 },
    { 0,  0,  0,  0,  0 },
};

int main(void)
{
    int dist[V], prev[V];
    bool done[V] = {false};

    for (int i = 0; i < V; i++) { dist[i] = INF; prev[i] = -1; }
    dist[0] = 0;

    for (int step = 0; step < V; step++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (dist[u] == INF) break;
        done[u] = true;

        for (int v = 0; v < V; v++)
            if (weight[u][v] && dist[u] + weight[u][v] < dist[v]) {
                dist[v] = dist[u] + weight[u][v];
                prev[v] = u;
            }
    }

    printf("vertex  distance  path\n");
    for (int v = 0; v < V; v++) {
        printf("%6d  %8d  ", v, dist[v]);
        int path[V], n = 0, x = v;
        while (x != -1 && n < V) { path[n++] = x; x = prev[x]; }
        for (int i = n - 1; i >= 0; i--) printf("%d%s", path[i], i ? " -> " : "");
        printf("\n");
    }
    printf("\nO(V^2) here; O((V+E) log V) with a heap.\n");
    return 0;
}

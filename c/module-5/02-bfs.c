/* 5.6-5.7  Breadth-first search: levels, parents, and O(V+E) time. */
#include <stdio.h>
#include <stdbool.h>

#define V 6

static int adj[V][V] = {
    /* 0  1  2  3  4  5 */
    {  0, 1, 1, 0, 0, 0 },
    {  1, 0, 0, 1, 0, 0 },
    {  1, 0, 0, 1, 1, 0 },
    {  0, 1, 1, 0, 0, 1 },
    {  0, 0, 1, 0, 0, 0 },
    {  0, 0, 0, 1, 0, 0 },
};

void bfs(int source)
{
    int queue[V], head = 0, tail = 0;
    int level[V], parent[V];
    bool seen[V] = {false};

    seen[source] = true; parent[source] = -1; level[source] = 0;
    queue[tail++] = source;

    printf("visit order:");
    while (head < tail) {
        int u = queue[head++];
        printf(" %d(level %d)", u, level[u]);
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !seen[v]) {
                seen[v] = true;
                parent[v] = u;
                level[v] = level[u] + 1;
                queue[tail++] = v;
            }
    }
    printf("\n\nvertex  level  parent\n");
    for (int v = 0; v < V; v++)
        printf("%6d  %5d  %6d\n", v, level[v], parent[v]);
}

int main(void) { bfs(0); return 0; }

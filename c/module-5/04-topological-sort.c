/* 5.14  Topological sort of a DAG by DFS departure times. */
#include <stdio.h>
#include <stdbool.h>

#define V 6

/* Directed: edge u -> v means u must come before v. */
static int adj[V][V] = {
    { 0, 1, 1, 0, 0, 0 },   /* 0: programming   */
    { 0, 0, 0, 1, 0, 0 },   /* 1: data types    */
    { 0, 0, 0, 1, 1, 0 },   /* 2: control flow  */
    { 0, 0, 0, 0, 0, 1 },   /* 3: arrays        */
    { 0, 0, 0, 0, 0, 1 },   /* 4: functions     */
    { 0, 0, 0, 0, 0, 0 },   /* 5: pointers      */
};

static const char *name[] = {"programming", "data types", "control flow",
                             "arrays", "functions", "pointers"};

static bool seen[V];
static int  order[V], at = 0;

static void dfs(int u)
{
    seen[u] = true;
    for (int v = 0; v < V; v++)
        if (adj[u][v] && !seen[v]) dfs(v);
    order[at++] = u;               /* finished last -> comes first */
}

int main(void)
{
    for (int u = 0; u < V; u++) if (!seen[u]) dfs(u);

    printf("topological order:\n");
    for (int i = V - 1; i >= 0; i--)
        printf("  %d. %s\n", V - i, name[order[i]]);
    return 0;
}

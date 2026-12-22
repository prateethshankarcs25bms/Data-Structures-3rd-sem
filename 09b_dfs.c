#include <stdio.h>
#define MAX 10

int adj[MAX][MAX], seen[MAX];

/* returns how many vertices were reached */
int dfs(int n, int u)
{
    int reached = 1;
    seen[u] = 1;
    printf("%d ", u + 1);
    for (int v = 0; v < n; v++)
        if (adj[u][v] && !seen[v])
            reached += dfs(n, v);
    return reached;
}

int main(void)
{
    int n;
    printf("Number of vertices (max %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;
    printf("Adjacency matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (scanf("%d", &adj[i][j]) != 1) return 1;
    printf("DFS traversal: ");
    int reached = dfs(n, 0);
    printf("\nGraph is %s\n", reached == n ? "connected" : "not connected");
    return 0;
}

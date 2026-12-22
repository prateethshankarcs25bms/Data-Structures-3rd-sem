#include <stdio.h>
#define MAX 10

int adj[MAX][MAX];

void bfs(int n, int src)
{
    int queue[MAX], seen[MAX] = {0};
    int head = 0, tail = 0;

    queue[tail++] = src;
    seen[src] = 1;
    while (head < tail) {
        int u = queue[head++];
        printf("%d ", u + 1);
        for (int v = 0; v < n; v++)
            if (adj[u][v] && !seen[v]) {
                seen[v] = 1;
                queue[tail++] = v;
            }
    }
    printf("\n");
}

int main(void)
{
    int n, src;
    printf("Number of vertices (max %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;
    printf("Adjacency matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (scanf("%d", &adj[i][j]) != 1) return 1;
    printf("Source vertex: ");
    if (scanf("%d", &src) != 1 || src < 1 || src > n) return 1;
    printf("BFS order: ");
    bfs(n, src - 1);
    return 0;
}

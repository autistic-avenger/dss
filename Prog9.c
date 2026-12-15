/* ============================================================
   EXPERIMENT 9: ROAD TRIP EXPLORER (GRAPH BFS & DFS)
   ============================================================ */
#include <stdio.h>
#include <string.h>

#define MAX 20

int graph[MAX][MAX], visited[MAX], n;

void dfs(int src) {
    printf("%d ", src);
    visited[src] = 1;

    for (int i = 0; i < n; i++) {
        if (graph[src][i] == 1 && visited[i] == 0)
            dfs(i);
    }
}

void bfs(int src) {
    int queue[MAX], front = 0, rear = 0;

    visited[src] = 1;
    queue[rear++] = src;

    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        for (int i = 0; i < n; i++) {
            if (graph[current][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

int main() {
    char method[10];
    int src;

    printf("Enter number of cities: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of cities\n");
        return 0;
    }

    printf("Enter adjacency matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    printf("Enter traversal (BFS/DFS): ");
    scanf("%9s", method);

    printf("Enter starting city: ");
    scanf("%d", &src);

    if (src < 0 || src >= n) {
        printf("Invalid starting city\n");
        return 0;
    }

    for (int i = 0; i < n; i++) visited[i] = 0;

    if (strcmp(method, "DFS") == 0) {
        printf("DFS Traversal: ");
        dfs(src);
    } else if (strcmp(method, "BFS") == 0) {
        printf("BFS Traversal: ");
        bfs(src);
    } else {
        printf("Invalid traversal method\n");
    }

    printf("\n");
    return 0;
}

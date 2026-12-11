#include <stdio.h>

#define _CRT_SECURE_NO_WARNINGS
#define N 7
#define INF 1000000000

int g[N][N];

void addEdge(int a, int b, int w) {
    g[a][b] = w;
    g[b][a] = w;
}

void dijkstra(int s, int dist[], int path[]) {
    int visited[N] = {0};
    for (int i = 0; i < N; i++) dist[i] = INF;
    dist[s] = 0;

    for (int i = 0; i < N; i++) {
        int u = -1;
        for (int j = 0; j < N; j++) {
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) u = j;
        }
        if (u == -1 || dist[u] == INF) break;
        visited[u] = 1;
        path[i] = u;

        for (int v = 0; v < N; v++) {
            if (g[u][v] && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
            }
        }
        
        printf("[STEP %d]\n", i);
            printf("distance = { ");
            for(int j = 0; j < N; j++) {
                printf("%d ", dist[j]);
            }
            printf("}\n");
            printf("visited = { ");
            for(int j = 0; j < N; j++) {
                printf("%d ", visited[j]);
            }
            printf("}\n\n");

            
    }

    
  
        
}

int main(void) {
    FILE *fp = fopen("data01.txt", "r");
    if(fp == NULL) {
        return 1;
    }

    int s, e, w;
    while(fscanf(fp, "%d %d %d", &s, &e, &w) == 3) {
        addEdge(s, e, w);
    }

    int p = 0, shortest = INF;
    int dist[N] = {0};
    int path[N] = {0};

    dijkstra(p, dist, path);

    for(int i = 1; i < N; i++) {
        if(shortest > dist[i])
            shortest = dist[i];
    }

    printf("Result Shortest Path: ");
    for(int i = 0; i < N; i++) {
        printf("%d ", path[i]);
    }
    printf("\nResult Total Weight: %d\n", shortest);

    fclose(fp);
    return 0;
}
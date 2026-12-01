/* data.txt의 간선 목록(정점 수 n, 간선 수 m, 이어서 u v w)을 읽어 무방향 가중치 인접 행렬로 바꾼 뒤
   Dijkstra 알고리즘으로 정점 0에서 모든 정점까지의 최단 거리를 구해 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define MAX_VERTICES 100
#define INF 1000000

typedef struct GraphType {
    int n;
    int weight[MAX_VERTICES][MAX_VERTICES];
} GraphType;

int distance[MAX_VERTICES];
int found[MAX_VERTICES];

void graph_init(GraphType *g, int n)
{
    int i, j;
    g->n = n;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            g->weight[i][j] = (i == j) ? 0 : INF;
}

void insert_edge(GraphType *g, int u, int v, int w)
{
    g->weight[u][v] = w;
    g->weight[v][u] = w;
}

int choose(int distance[], int n, int found[])
{
    int i, min, minpos;
    min = INF;
    minpos = -1;
    for (i = 0; i < n; i++)
        if (distance[i] < min && !found[i]) {
            min = distance[i];
            minpos = i;
        }
    return minpos;
}

void shortest_path(GraphType *g, int start)
{
    int i, u, w;
    for (i = 0; i < g->n; i++) {
        distance[i] = g->weight[start][i];
        found[i] = FALSE;
    }
    found[start] = TRUE;
    distance[start] = 0;
    for (i = 0; i < g->n - 1; i++) {
        u = choose(distance, g->n, found);
        if (u == -1) break;
        found[u] = TRUE;
        for (w = 0; w < g->n; w++)
            if (!found[w])
                if (distance[u] + g->weight[u][w] < distance[w])
                    distance[w] = distance[u] + g->weight[u][w];
    }
}

int main(void)
{
    FILE *fp;
    GraphType g;
    int n, m, i, u, v, w;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d %d", &n, &m);
    graph_init(&g, n);
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d %d", &u, &v, &w);
        insert_edge(&g, u, v, w);
    }
    fclose(fp);

    shortest_path(&g, 0);
    printf("정점 0에서의 최단 거리\n");
    for (i = 0; i < g.n; i++)
        printf("  0 -> %d : %d\n", i, distance[i]);
    return 0;
}

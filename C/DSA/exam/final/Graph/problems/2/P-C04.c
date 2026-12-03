/* data.txt에서 방향 그래프의 간선 목록과 질의(출발, 도착) 여러 개를 읽는다.
   질의마다 Dijkstra를 수행하여 최단 거리와 경로를 출력하고, 도착할 수 없으면 "도달 불가"를 출력한다. */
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
int previous[MAX_VERTICES];

void graph_init(GraphType *g, int n)
{
    int i, j;
    g->n = n;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            g->weight[i][j] = (i == j) ? 0 : INF;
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
        distance[i] = INF;
        found[i] = FALSE;
        previous[i] = -1;
    }
    distance[start] = 0;
    for (i = 0; i < g->n; i++) {
        u = choose(distance, g->n, found);
        if (u == -1) break;
        found[u] = TRUE;
        for (w = 0; w < g->n; w++)
            if (!found[w] && distance[u] + g->weight[u][w] < distance[w]) {
                distance[w] = distance[u] + g->weight[u][w];
                previous[w] = u;
            }
    }
}

void print_path(int v)
{
    if (previous[v] == -1) {
        printf("%d", v);
        return;
    }
    print_path(previous[v]);
    printf(" -> %d", v);
}

int main(void)
{
    FILE *fp;
    GraphType g;
    int n, m, q, i, u, v, w, s, t;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d %d", &n, &m);
    graph_init(&g, n);
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d %d", &u, &v, &w);
        g.weight[u][v] = w;
    }
    fscanf(fp, "%d", &q);
    for (i = 1; i <= q; i++) {
        fscanf(fp, "%d %d", &s, &t);
        shortest_path(&g, s);
        printf("질의 %d (%d -> %d): ", i, s, t);
        if (distance[t] == INF) {
            printf("도달 불가\n");
        }
        else {
            printf("거리 %d, 경로 ", distance[t]);
            print_path(t);
            printf("\n");
        }
    }
    fclose(fp);
    return 0;
}

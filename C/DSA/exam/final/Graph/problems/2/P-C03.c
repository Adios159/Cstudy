/* data.txt에서 가중치 인접 행렬(-1은 간선 없음)과 출발 정점을 읽어 Dijkstra를 수행한다.
   갱신될 때마다 previous 배열에 직전 정점을 기록하고, 이를 역추적하여 각 정점까지의 최단 경로를 출력한다. */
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
    int i, j, w, start;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d", &g.n);
    for (i = 0; i < g.n; i++) {
        for (j = 0; j < g.n; j++) {
            fscanf(fp, "%d", &w);
            if (w < 0) w = INF;
            g.weight[i][j] = w;
        }
    }
    fscanf(fp, "%d", &start);
    fclose(fp);

    shortest_path(&g, start);
    for (i = 0; i < g.n; i++) {
        printf("정점 %d: 거리 %2d, 경로 ", i, distance[i]);
        print_path(i);
        printf("\n");
    }
    return 0;
}

/* data.txt에서 도시 이름 목록, 도로(도시 도시 거리) 목록, 출발 도시를 읽어 무방향 가중치 그래프를 만든다.
   출발 도시에서 Dijkstra를 수행하여 모든 도시까지의 최단 거리와 경로를 도시 이름으로 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_VERTICES 100
#define INF 1000000

typedef struct GraphType {
    int n;
    int weight[MAX_VERTICES][MAX_VERTICES];
    char name[MAX_VERTICES][20];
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

int find_index(GraphType *g, char *s)
{
    int i;
    for (i = 0; i < g->n; i++)
        if (strcmp(g->name[i], s) == 0)
            return i;
    return -1;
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

void print_path(GraphType *g, int v)
{
    if (previous[v] == -1) {
        printf("%s", g->name[v]);
        return;
    }
    print_path(g, previous[v]);
    printf(" -> %s", g->name[v]);
}

int main(void)
{
    FILE *fp;
    GraphType g;
    int n, m, i, u, v, w, start;
    char a[20], b[20];

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d %d", &n, &m);
    graph_init(&g, n);
    for (i = 0; i < n; i++)
        fscanf(fp, "%s", g.name[i]);
    for (i = 0; i < m; i++) {
        fscanf(fp, "%s %s %d", a, b, &w);
        u = find_index(&g, a);
        v = find_index(&g, b);
        if (u == -1 || v == -1) {
            printf("알 수 없는 도시: %s %s\n", a, b);
            continue;
        }
        g.weight[u][v] = w;
        g.weight[v][u] = w;
    }
    fscanf(fp, "%s", a);
    fclose(fp);

    start = find_index(&g, a);
    if (start == -1) {
        printf("출발 도시가 없습니다\n");
        return 1;
    }
    shortest_path(&g, start);
    for (i = 0; i < g.n; i++) {
        printf("%s -> %s : ", g.name[start], g.name[i]);
        if (distance[i] == INF) {
            printf("도달 불가\n");
            continue;
        }
        printf("%d km, ", distance[i]);
        print_path(&g, i);
        printf("\n");
    }
    return 0;
}

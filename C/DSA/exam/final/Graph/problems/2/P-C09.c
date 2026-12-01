/* data.txt의 방향 가중치 인접 행렬(-1은 간선 없음)을 읽는다.
   (1) 강의의 Dijkstra를 모든 정점을 출발점으로 n번 실행한 결과 D[i][j]와
   (2) 강의의 Floyd 결과 A[i][j]를 구해 출력하고, 두 결과가 서로 다른 쌍의 개수를 센다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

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
int A[MAX_VERTICES][MAX_VERTICES];
int D[MAX_VERTICES][MAX_VERTICES];

int choose(int distance[], int n, int found[])
{
    int i, min, minpos;
    min = INT_MAX;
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
        found[u] = TRUE;
        for (w = 0; w < g->n; w++)
            if (!found[w])
                if (distance[u] + g->weight[u][w] < distance[w])
                    distance[w] = distance[u] + g->weight[u][w];
    }
}

void floyd(GraphType *g)
{
    int i, j, k;
    for (i = 0; i < g->n; i++)
        for (j = 0; j < g->n; j++)
            A[i][j] = g->weight[i][j];
    for (k = 0; k < g->n; k++)
        for (i = 0; i < g->n; i++)
            for (j = 0; j < g->n; j++)
                if (A[i][k] + A[k][j] < A[i][j])
                    A[i][j] = A[i][k] + A[k][j];
}

void print_matrix(GraphType *g, int M[][MAX_VERTICES])
{
    int i, j;
    for (i = 0; i < g->n; i++) {
        for (j = 0; j < g->n; j++) {
            if (M[i][j] == INF)
                printf("  * ");
            else
                printf("%3d ", M[i][j]);
        }
        printf("\n");
    }
}

int main(void)
{
    FILE *fp;
    GraphType g;
    int i, j, w, diff;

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
    fclose(fp);

    for (i = 0; i < g.n; i++) {
        shortest_path(&g, i);
        for (j = 0; j < g.n; j++)
            D[i][j] = distance[j];
    }
    floyd(&g);

    printf("[Dijkstra x n]\n");
    print_matrix(&g, D);
    printf("[Floyd]\n");
    print_matrix(&g, A);
    diff = 0;
    for (i = 0; i < g.n; i++)
        for (j = 0; j < g.n; j++)
            if (D[i][j] != A[i][j]) {
                printf("불일치: (%d, %d) Dijkstra=%d Floyd=%d\n", i, j, D[i][j], A[i][j]);
                diff++;
            }
    printf("서로 다른 쌍: %d개\n", diff);
    return 0;
}

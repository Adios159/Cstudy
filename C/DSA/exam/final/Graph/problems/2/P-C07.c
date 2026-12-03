/* data.txt에서 방향 그래프의 간선 목록과 질의(출발, 도착) 여러 개를 읽는다.
   Floyd 알고리즘을 수행하면서 갱신될 때마다 거쳐 간 중간 정점 k를 mid 배열에 저장하고,
   이를 재귀로 풀어서 질의마다 최단 거리와 경로를 출력한다. */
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

int A[MAX_VERTICES][MAX_VERTICES];
int mid[MAX_VERTICES][MAX_VERTICES];

void graph_init(GraphType *g, int n)
{
    int i, j;
    g->n = n;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            g->weight[i][j] = (i == j) ? 0 : INF;
}

void floyd(GraphType *g)
{
    int i, j, k;
    for (i = 0; i < g->n; i++)
        for (j = 0; j < g->n; j++) {
            A[i][j] = g->weight[i][j];
            mid[i][j] = -1;
        }
    for (k = 0; k < g->n; k++)
        for (i = 0; i < g->n; i++)
            for (j = 0; j < g->n; j++)
                if (A[i][k] + A[k][j] < A[i][j]) {
                    A[i][j] = A[i][k] + A[k][j];
                    mid[i][j] = k;
                }
}

void print_rest(int i, int j)
{
    int k = mid[i][j];
    if (k == -1) {
        printf(" -> %d", j);
        return;
    }
    print_rest(i, k);
    print_rest(k, j);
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
    floyd(&g);
    for (i = 0; i < q; i++) {
        fscanf(fp, "%d %d", &s, &t);
        printf("%d -> %d : ", s, t);
        if (A[s][t] == INF) {
            printf("경로 없음\n");
            continue;
        }
        printf("거리 %d, 경로 %d", A[s][t], s);
        if (s != t) print_rest(s, t);
        printf("\n");
    }
    fclose(fp);
    return 0;
}

/* data.txt의 방향 가중치 인접 행렬(-1은 간선 없음)을 읽어 강의의 Floyd 알고리즘을 그대로 재현한다.
   초기 A 배열과 k = 0 .. n-1 처리가 끝날 때마다 printA로 행렬을 출력한다. */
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

void printA(GraphType *g)
{
    int i, j;
    printf("===============================\n");
    for (i = 0; i < g->n; i++) {
        for (j = 0; j < g->n; j++) {
            if (A[i][j] == INF)
                printf("  * ");
            else
                printf("%3d ", A[i][j]);
        }
        printf("\n");
    }
    printf("===============================\n");
}

void floyd(GraphType *g)
{
    int i, j, k;
    for (i = 0; i < g->n; i++)
        for (j = 0; j < g->n; j++)
            A[i][j] = g->weight[i][j];
    printA(g);
    for (k = 0; k < g->n; k++) {
        for (i = 0; i < g->n; i++)
            for (j = 0; j < g->n; j++)
                if (A[i][k] + A[k][j] < A[i][j])
                    A[i][j] = A[i][k] + A[k][j];
        printA(g);
    }
}

int main(void)
{
    FILE *fp;
    GraphType g;
    int i, j, w;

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

    floyd(&g);
    return 0;
}

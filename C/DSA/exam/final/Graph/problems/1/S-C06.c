/* 정점마다 방문 여부를 확인하고 미방문 정점에서 DFS를 시작할 때마다 연결 성분을 하나씩 센다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define TRUE 1
#define FALSE 0
#define MAX_VERTICES 50

typedef struct GraphNode {
    int vertex;
    struct GraphNode *link;
} GraphNode;

typedef struct GraphType {
    int n;
    GraphNode *adj_list[MAX_VERTICES];
} GraphType;

int visited[MAX_VERTICES];

void init(GraphType *g)
{
    int v;
    g->n = 0;
    for (v = 0; v < MAX_VERTICES; v++)
        g->adj_list[v] = NULL;
}

void insert_vertex(GraphType *g, int v)
{
    if (v >= MAX_VERTICES) {
        fprintf(stderr, "그래프: 정점의 개수 초과\n");
        return;
    }
    g->n++;
}

void insert_edge(GraphType *g, int u, int v)
{
    GraphNode *node;
    if (u >= g->n || v >= g->n) {
        fprintf(stderr, "그래프: 정점 번호 오류\n");
        return;
    }
    node = (GraphNode *)malloc(sizeof(GraphNode));
    node->vertex = v;
    node->link = g->adj_list[u];
    g->adj_list[u] = node;
}

void print_adj_list(GraphType *g)
{
    int i;
    GraphNode *p;
    for (i = 0; i < g->n; i++) {
        p = g->adj_list[i];
        printf("정점 %d의 인접 리스트 ", i);
        while (p != NULL) {
            printf("-> %d ", p->vertex);
            p = p->link;
        }
        printf("\n");
    }
}

void free_graph(GraphType *g)
{
    int i;
    GraphNode *p, *next;
    for (i = 0; i < g->n; i++) {
        p = g->adj_list[i];
        while (p != NULL) {
            next = p->link;
            free(p);
            p = next;
        }
        g->adj_list[i] = NULL;
    }
}

int size;

void dfs_list(GraphType *g, int v)
{
    GraphNode *w;
    visited[v] = TRUE;
    size++;
    printf(" %d", v);
    for (w = g->adj_list[v]; w; w = w->link)
        if (!visited[w->vertex])
            dfs_list(g, w->vertex);
}

int main(void)
{
    FILE *fp;
    GraphType *g;
    int n, m, i, u, v;
    int count = 0, best = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    g = (GraphType *)malloc(sizeof(GraphType));
    if (g == NULL) {
        fclose(fp);
        return 1;
    }
    init(g);
    fscanf(fp, "%d %d", &n, &m);
    for (i = 0; i < n; i++)
        insert_vertex(g, i);
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d", &u, &v);
        insert_edge(g, u, v);
        insert_edge(g, v, u);
    }
    fclose(fp);

    for (i = 0; i < n; i++) {
        if (!visited[i]) {
            count++;
            size = 0;
            printf("성분 %d:", count);
            dfs_list(g, i);
            printf(" (크기 %d)\n", size);
            if (size > best)
                best = size;
        }
    }
    printf("연결 성분 수: %d\n", count);
    printf("가장 큰 성분의 크기: %d\n", best);

    free_graph(g);
    free(g);
    return 0;
}

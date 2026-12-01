/* 케이스마다 인접 리스트 그래프를 만들고, DFS 중 부모가 아닌 이미 방문한 정점을 만나면 사이클로 판단한다. */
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

int has_cycle(GraphType *g, int v, int parent)
{
    GraphNode *w;
    visited[v] = TRUE;
    for (w = g->adj_list[v]; w; w = w->link) {
        if (!visited[w->vertex]) {
            if (has_cycle(g, w->vertex, v))
                return TRUE;
        }
        else if (w->vertex != parent)
            return TRUE;
    }
    return FALSE;
}

int main(void)
{
    FILE *fp;
    GraphType *g;
    int t, k, n, m, i, u, v, found;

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
    fscanf(fp, "%d", &t);
    for (k = 1; k <= t; k++) {
        init(g);
        fscanf(fp, "%d %d", &n, &m);
        for (i = 0; i < n; i++) {
            insert_vertex(g, i);
            visited[i] = FALSE;
        }
        for (i = 0; i < m; i++) {
            fscanf(fp, "%d %d", &u, &v);
            insert_edge(g, u, v);
            insert_edge(g, v, u);
        }
        found = FALSE;
        for (i = 0; i < n && !found; i++)
            if (!visited[i])
                found = has_cycle(g, i, -1);
        printf("그래프 %d: %s\n", k, found ? "사이클 있음" : "사이클 없음");
        free_graph(g);
    }
    fclose(fp);

    free(g);
    return 0;
}

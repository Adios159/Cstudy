/*
 * Kruskal을 수행하고 선택한 간선 수가 n-1보다 작으면 비연결 그래프로 판단하여 연결 성분 수를 출력한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 100
#define MAX_EDGES 200
#define INF 1000

int parent[MAX_VERTICES];

void set_init(int n)
{
    int i;
    for (i = 0; i < n; i++)
        parent[i] = -1;
}

int set_find(int curr)
{
    while (parent[curr] != -1)
        curr = parent[curr];
    return curr;
}

void set_union(int a, int b)
{
    int root1 = set_find(a);
    int root2 = set_find(b);
    if (root1 != root2)
        parent[root1] = root2;
}

struct Edge {
    int start, end, weight;
};

typedef struct GraphType {
    int nv;
    int n;
    struct Edge edges[MAX_EDGES];
} GraphType;

void graph_init(GraphType *g)
{
    int i;
    g->nv = 0;
    g->n = 0;
    for (i = 0; i < MAX_EDGES; i++) {
        g->edges[i].start = 0;
        g->edges[i].end = 0;
        g->edges[i].weight = INF;
    }
}

void insert_edge(GraphType *g, int start, int end, int w)
{
    g->edges[g->n].start = start;
    g->edges[g->n].end = end;
    g->edges[g->n].weight = w;
    g->n++;
}

int compare(const void *a, const void *b)
{
    struct Edge *x = (struct Edge *)a;
    struct Edge *y = (struct Edge *)b;
    return (x->weight - y->weight);
}

int kruskal(GraphType *g, int *total)
{
    int edge_accepted = 0;
    int i = 0;
    int uset, vset;
    struct Edge e;

    set_init(g->nv);
    qsort(g->edges, g->n, sizeof(struct Edge), compare);
    *total = 0;
    for (i = 0; i < g->n && edge_accepted < g->nv - 1; i++) {
        e = g->edges[i];
        uset = set_find(e.start);
        vset = set_find(e.end);
        if (uset != vset) {
            printf("간선 (%d,%d) %d 선택\n", e.start, e.end, e.weight);
            edge_accepted++;
            *total += e.weight;
            set_union(uset, vset);
        }
    }
    return edge_accepted;
}

int main(void)
{
    FILE *fp;
    GraphType *g;
    int m, i, s, e, w;
    int accepted, total;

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
    graph_init(g);
    fscanf(fp, "%d %d", &g->nv, &m);
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d %d", &s, &e, &w);
        insert_edge(g, s, e, w);
    }
    fclose(fp);

    accepted = kruskal(g, &total);
    if (accepted == g->nv - 1)
        printf("최소 신장 트리의 총 비용: %d\n", total);
    else {
        printf("신장 트리를 만들 수 없음: 연결 성분 %d개\n", g->nv - accepted);
        printf("각 성분의 최소 신장 트리 비용의 합: %d\n", total);
    }
    free(g);
    return 0;
}

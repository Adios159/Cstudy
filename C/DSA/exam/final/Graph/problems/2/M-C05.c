/*
 * 강의 Kruskal 코드의 종료 조건 버그(간선 수를 정점 수로 착각)를 고쳐 MST를 구하고 몇 개의 간선을 검사했는지 출력한다.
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

int kruskal(GraphType *g)
{
    int edge_accepted = 0;
    int i = 0;
    int uset, vset;
    struct Edge e;

    set_init(g->nv);
    qsort(g->edges, g->n, sizeof(struct Edge), compare);

    while (edge_accepted < g->nv - 1 && i < g->n) {
        e = g->edges[i];
        uset = set_find(e.start);
        vset = set_find(e.end);
        if (uset != vset) {
            printf("간선 (%d,%d) %d 선택\n", e.start, e.end, e.weight);
            edge_accepted++;
            set_union(uset, vset);
        }
        i++;
    }
    printf("검사한 간선: %d / %d\n", i, g->n);
    return edge_accepted;
}

int main(void)
{
    FILE *fp;
    GraphType *g;
    int m, i, s, e, w, cnt;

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

    cnt = kruskal(g);
    printf("선택한 간선 수: %d (정점 수 %d)\n", cnt, g->nv);
    free(g);
    return 0;
}

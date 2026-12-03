/*
 * 도시 이름에 번호를 붙여 간선 배열을 만들고 Kruskal 알고리즘으로 최소 총 길이의 도로망을 구한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_VERTICES 100
#define MAX_EDGES 200
#define INF 1000
#define NAME_LEN 20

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

char names[MAX_VERTICES][NAME_LEN];
int city_count = 0;

int find_city(const char *name)
{
    int i;
    for (i = 0; i < city_count; i++)
        if (strcmp(names[i], name) == 0)
            return i;
    strcpy(names[city_count], name);
    return city_count++;
}

void kruskal(GraphType *g)
{
    int edge_accepted = 0;
    int i = 0, total = 0;
    int uset, vset;
    struct Edge e;

    set_init(g->nv);
    qsort(g->edges, g->n, sizeof(struct Edge), compare);

    while (edge_accepted < g->nv - 1 && i < g->n) {
        e = g->edges[i];
        uset = set_find(e.start);
        vset = set_find(e.end);
        if (uset != vset) {
            printf("%s - %s (%dkm)\n", names[e.start], names[e.end], e.weight);
            edge_accepted++;
            total += e.weight;
            set_union(uset, vset);
        }
        i++;
    }
    printf("총 길이: %dkm\n", total);
}

int main(void)
{
    FILE *fp;
    GraphType *g;
    char a[NAME_LEN], b[NAME_LEN];
    int w;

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
    while (fscanf(fp, "%19s %19s %d", a, b, &w) == 3)
        insert_edge(g, find_city(a), find_city(b), w);
    fclose(fp);
    g->nv = city_count;

    kruskal(g);
    free(g);
    return 0;
}

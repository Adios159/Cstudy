/*
 * 여러 그래프에 대해 위상 정렬을 수행하고, 출력한 정점 수가 n보다 작으면 사이클이 있다고 판별한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 50
#define MAX_STACK_SIZE 100

typedef struct GraphNode {
    int vertex;
    struct GraphNode *link;
} GraphNode;

typedef struct GraphType {
    int n;
    GraphNode *adj_list[MAX_VERTICES];
} GraphType;

void graph_init(GraphType *g)
{
    int v;
    g->n = 0;
    for (v = 0; v < MAX_VERTICES; v++)
        g->adj_list[v] = NULL;
}

void insert_vertex(GraphType *g, int v)
{
    (void)v;
    if (((g->n) + 1) > MAX_VERTICES) {
        fprintf(stderr, "그래프: 정점의 개수 초과");
        return;
    }
    g->n++;
}

void insert_edge(GraphType *g, int u, int v)
{
    GraphNode *node;
    if (u >= g->n || v >= g->n) {
        fprintf(stderr, "그래프: 정점 번호 오류");
        return;
    }
    node = (GraphNode *)malloc(sizeof(GraphNode));
    node->vertex = v;
    node->link = g->adj_list[u];
    g->adj_list[u] = node;
}

void free_graph(GraphType *g)
{
    int v;
    GraphNode *node, *next;
    for (v = 0; v < g->n; v++) {
        node = g->adj_list[v];
        while (node != NULL) {
            next = node->link;
            free(node);
            node = next;
        }
        g->adj_list[v] = NULL;
    }
}

typedef int element;
typedef struct {
    element stack[MAX_STACK_SIZE];
    int top;
} StackType;

void init(StackType *s) { s->top = -1; }
int is_empty(StackType *s) { return s->top == -1; }
int is_full(StackType *s) { return s->top == MAX_STACK_SIZE - 1; }

void push(StackType *s, element item)
{
    if (is_full(s)) {
        fprintf(stderr, "스택 포화 에러\n");
        return;
    }
    s->stack[++(s->top)] = item;
}

element pop(StackType *s)
{
    if (is_empty(s)) {
        fprintf(stderr, "스택 공백 에러\n");
        exit(1);
    }
    return s->stack[(s->top)--];
}

                                // 스택, 그래프 자료구조 코드 //

int topo_sort(GraphType *g)
{
    int i, count = 0;
    StackType s;
    GraphNode *node;
    int *in_degree = (int *)malloc(g->n * sizeof(int));

    for (i = 0; i < g->n; i++)
        in_degree[i] = 0;
    for (i = 0; i < g->n; i++) {
        node = g->adj_list[i];
        while (node != NULL) {
            in_degree[node->vertex]++;
            node = node->link;
        }
    }
    init(&s);
    for (i = 0; i < g->n; i++) {
        if (in_degree[i] == 0) push(&s, i);
    }
    while (!is_empty(&s)) {
        int w = pop(&s);
        printf("%d ", w);
        count++;
        node = g->adj_list[w];
        while (node != NULL) {
            int u = node->vertex;
            in_degree[u]--;
            if (in_degree[u] == 0) push(&s, u);
            node = node->link;
        }
    }
    free(in_degree);
    printf("\n");
    return (count == g->n);
}

int main(void)
{
    FILE *fp;
    GraphType g;
    int t, c, n, m, i, u, v;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d", &t);
    for (c = 1; c <= t; c++) {
        fscanf(fp, "%d %d", &n, &m);
        graph_init(&g);
        for (i = 0; i < n; i++)
            insert_vertex(&g, i);
        for (i = 0; i < m; i++) {
            fscanf(fp, "%d %d", &u, &v);
            insert_edge(&g, u, v);
        }
        printf("[사례 %d] ", c);
        if (topo_sort(&g))
            printf("위상 정렬 성공\n");
        else
            printf("사이클이 있어 위상 정렬 불가\n");
        free_graph(&g);
    }
    fclose(fp);
    return 0;
}

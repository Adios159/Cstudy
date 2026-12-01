/*
 * 과목명을 정점 번호로 바꿔 인접 리스트를 만들고 스택 기반 위상 정렬로 수강 가능한 순서를 출력한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_VERTICES 50
#define MAX_STACK_SIZE 100
#define NAME_LEN 30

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

void calc_in_degree(GraphType *g, int *in_degree)
{
    int i;
    GraphNode *node;
    for (i = 0; i < g->n; i++)
        in_degree[i] = 0;
    for (i = 0; i < g->n; i++)
        for (node = g->adj_list[i]; node != NULL; node = node->link)
            in_degree[node->vertex]++;
}

char names[MAX_VERTICES][NAME_LEN];
int name_count = 0;

int find_name(const char *name)
{
    int i;
    for (i = 0; i < name_count; i++)
        if (strcmp(names[i], name) == 0)
            return i;
    strcpy(names[name_count], name);
    return name_count++;
}

int main(void)
{
    FILE *fp;
    GraphType g;
    StackType s;
    GraphNode *node;
    char a[NAME_LEN], b[NAME_LEN];
    int pairs[MAX_VERTICES * 2][2];
    int in_degree[MAX_VERTICES];
    int m = 0, i, w, u, count = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (fscanf(fp, "%29s %29s", a, b) == 2) {
        pairs[m][0] = find_name(a);
        pairs[m][1] = find_name(b);
        m++;
    }
    fclose(fp);

    graph_init(&g);
    for (i = 0; i < name_count; i++)
        insert_vertex(&g, i);
    for (i = 0; i < m; i++)
        insert_edge(&g, pairs[i][0], pairs[i][1]);

    calc_in_degree(&g, in_degree);
    init(&s);
    for (i = 0; i < g.n; i++)
        if (in_degree[i] == 0) push(&s, i);
    printf("수강 순서:");
    while (!is_empty(&s)) {
        w = pop(&s);
        printf(" %s", names[w]);
        count++;
        for (node = g.adj_list[w]; node != NULL; node = node->link) {
            u = node->vertex;
            in_degree[u]--;
            if (in_degree[u] == 0) push(&s, u);
        }
    }
    printf("\n");
    if (count != g.n)
        printf("선수 관계에 사이클이 있습니다\n");
    free_graph(&g);
    return 0;
}

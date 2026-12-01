/*
 * 위상 정렬 (강의 알고리즘)
 *
 * 진입 차수가 0인 정점을 스택에 넣고,
 * 하나씩 꺼내 출력하면서 인접 정점의 진입 차수를 줄인다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES   50
#define MAX_STACK_SIZE 100

/* ==================== 그래프 (인접 리스트) ==================== */

typedef struct GraphNode {
    int vertex;
    struct GraphNode *link;
} GraphNode;

typedef struct GraphType {
    int n;                              // 정점의 개수
    GraphNode *adj_list[MAX_VERTICES];  // 정점별 인접 리스트
} GraphType;

void graph_init(GraphType *g)
{
    g->n = 0;
    for (int v = 0; v < MAX_VERTICES; v++)
        g->adj_list[v] = NULL;
}

// 정점 번호는 0부터 차례로 부여되므로 v는 사용하지 않는다.
void insert_vertex(GraphType *g, int v)
{
    (void)v;

    if (g->n + 1 > MAX_VERTICES) {
        fprintf(stderr, "그래프: 정점의 개수 초과");
        return;
    }
    g->n++;
}

// 방향 간선 u -> v 를 u의 인접 리스트 맨 앞에 삽입한다.
void insert_edge(GraphType *g, int u, int v)
{
    if (u >= g->n || v >= g->n) {
        fprintf(stderr, "그래프: 정점 번호 오류");
        return;
    }

    GraphNode *node = (GraphNode *)malloc(sizeof(GraphNode));
    node->vertex = v;
    node->link = g->adj_list[u];
    g->adj_list[u] = node;
}

void free_graph(GraphType *g)
{
    for (int v = 0; v < g->n; v++) {
        GraphNode *node = g->adj_list[v];

        while (node != NULL) {
            GraphNode *next = node->link;
            free(node);
            node = next;
        }
        g->adj_list[v] = NULL;
    }
}

/* ============================ 스택 ============================ */

typedef int element;

typedef struct {
    element stack[MAX_STACK_SIZE];
    int top;
} StackType;

void init(StackType *s)
{
    s->top = -1;
}

int is_empty(StackType *s)
{
    return s->top == -1;
}

int is_full(StackType *s)
{
    return s->top == MAX_STACK_SIZE - 1;
}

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

/* ========================== 위상 정렬 ========================== */

void topo_sort(GraphType *g)
{
    StackType s;
    int *in_degree = (int *)malloc(g->n * sizeof(int));

    // 1. 모든 정점의 진입 차수 계산
    for (int i = 0; i < g->n; i++)
        in_degree[i] = 0;

    for (int i = 0; i < g->n; i++) {
        for (GraphNode *node = g->adj_list[i]; node != NULL; node = node->link)
            in_degree[node->vertex]++;
    }

    // 2. 진입 차수가 0인 정점을 스택에 삽입
    init(&s);
    for (int i = 0; i < g->n; i++) {
        if (in_degree[i] == 0)
            push(&s, i);
    }

    // 3. 정점을 꺼내 출력하고, 인접 정점의 진입 차수 감소
    while (!is_empty(&s)) {
        int w = pop(&s);
        printf("정점 %d ->", w);

        for (GraphNode *node = g->adj_list[w]; node != NULL; node = node->link) {
            int u = node->vertex;

            if (--in_degree[u] == 0)
                push(&s, u);
        }
    }
    printf("\n");

    free(in_degree);
}

/* ============================ main ============================ */

int main(void)
{
    GraphType g;
    int n, m;  // 정점 수, 간선 수

    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }

    fscanf(fp, "%d %d", &n, &m);

    graph_init(&g);
    for (int i = 0; i < n; i++)
        insert_vertex(&g, i);

    for (int i = 0; i < m; i++) {
        int u, v;
        fscanf(fp, "%d %d", &u, &v);
        insert_edge(&g, u, v);
    }
    fclose(fp);

    topo_sort(&g);
    free_graph(&g);

    return 0;
}

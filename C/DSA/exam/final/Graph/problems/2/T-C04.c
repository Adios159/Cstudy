/*
 * 같은 방향 그래프를 스택과 큐로 각각 위상 정렬하여 두 방식의 출력 순서 차이를 보인다.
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
typedef struct {
    int data[MAX_STACK_SIZE];
    int front, rear;
} QueueType;

void q_init(QueueType *q) { q->front = q->rear = 0; }
int q_empty(QueueType *q) { return q->front == q->rear; }
void enqueue(QueueType *q, int item) { q->data[q->rear++] = item; }
int dequeue(QueueType *q) { return q->data[q->front++]; }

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

void topo_stack(GraphType *g)
{
    int in_degree[MAX_VERTICES];
    int i, w, u;
    StackType s;
    GraphNode *node;

    calc_in_degree(g, in_degree);
    init(&s);
    for (i = 0; i < g->n; i++)
        if (in_degree[i] == 0) push(&s, i);
    printf("스택:");
    while (!is_empty(&s)) {
        w = pop(&s);
        printf(" %d", w);
        for (node = g->adj_list[w]; node != NULL; node = node->link) {
            u = node->vertex;
            in_degree[u]--;
            if (in_degree[u] == 0) push(&s, u);
        }
    }
    printf("\n");
}

void topo_queue(GraphType *g)
{
    int in_degree[MAX_VERTICES];
    int i, w, u;
    QueueType q;
    GraphNode *node;

    calc_in_degree(g, in_degree);
    q_init(&q);
    for (i = 0; i < g->n; i++)
        if (in_degree[i] == 0) enqueue(&q, i);
    printf("큐  :");
    while (!q_empty(&q)) {
        w = dequeue(&q);
        printf(" %d", w);
        for (node = g->adj_list[w]; node != NULL; node = node->link) {
            u = node->vertex;
            in_degree[u]--;
            if (in_degree[u] == 0) enqueue(&q, u);
        }
    }
    printf("\n");
}

int main(void)
{
    FILE *fp;
    GraphType g;
    int n, m, i, u, v;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d %d", &n, &m);
    graph_init(&g);
    for (i = 0; i < n; i++)
        insert_vertex(&g, i);
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d", &u, &v);
        insert_edge(&g, u, v);
    }
    fclose(fp);

    topo_stack(&g);
    topo_queue(&g);
    free_graph(&g);
    return 0;
}

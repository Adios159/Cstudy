/*
 * 위상 정렬 순서로 각 작업의 가장 이른 시작/종료 시간을 구하고 가장 늦게 끝나는 작업에서 prev를 따라 임계 경로를 복원한다.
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

int main(void)
{
    FILE *fp;
    GraphType g;
    QueueType q;
    GraphNode *node;
    int dur[MAX_VERTICES], in_degree[MAX_VERTICES];
    int start[MAX_VERTICES], finish[MAX_VERTICES], prev[MAX_VERTICES];
    int path[MAX_VERTICES];
    int n, m, i, u, v, w, last, len;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d %d", &n, &m);
    graph_init(&g);
    for (i = 0; i < n; i++) {
        insert_vertex(&g, i);
        fscanf(fp, "%d", &dur[i]);
    }
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d", &u, &v);
        insert_edge(&g, u, v);
    }
    fclose(fp);

    calc_in_degree(&g, in_degree);
    q_init(&q);
    for (i = 0; i < n; i++) {
        start[i] = 0;
        prev[i] = -1;
        if (in_degree[i] == 0) enqueue(&q, i);
    }
    printf("작업  시작  종료\n");
    while (!q_empty(&q)) {
        w = dequeue(&q);
        finish[w] = start[w] + dur[w];
        printf("%4d  %4d  %4d\n", w, start[w], finish[w]);
        for (node = g.adj_list[w]; node != NULL; node = node->link) {
            u = node->vertex;
            if (finish[w] > start[u]) {
                start[u] = finish[w];
                prev[u] = w;
            }
            in_degree[u]--;
            if (in_degree[u] == 0) enqueue(&q, u);
        }
    }

    last = 0;
    for (i = 1; i < n; i++)
        if (finish[i] > finish[last]) last = i;
    printf("전체 소요 시간: %d\n", finish[last]);
    len = 0;
    for (w = last; w != -1; w = prev[w])
        path[len++] = w;
    printf("임계 경로:");
    for (i = len - 1; i >= 0; i--)
        printf(" %d", path[i]);
    printf("\n");
    free_graph(&g);
    return 0;
}

/* BFS로 parent 배열을 채운 뒤 도착 정점에서 거슬러 올라가 최소 간선 수 경로를 복원해 출력한다. */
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

#define MAX_QUEUE_SIZE 10

typedef int element;
typedef struct {
    element queue[MAX_QUEUE_SIZE];
    int front, rear;
} QueueType;

void queue_init(QueueType *q)
{
    q->front = q->rear = 0;
}

int is_empty(QueueType *q)
{
    return q->front == q->rear;
}

int is_full(QueueType *q)
{
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

void enqueue(QueueType *q, element item)
{
    if (is_full(q)) {
        fprintf(stderr, "큐가 포화상태입니다\n");
        exit(1);
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->queue[q->rear] = item;
}

element dequeue(QueueType *q)
{
    if (is_empty(q)) {
        fprintf(stderr, "큐가 공백상태입니다\n");
        exit(1);
    }
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return q->queue[q->front];
}

//////////////////////////////////////////////////////////////////////////////////////

int parent[MAX_VERTICES];

void bfs_path(GraphType *g, int s)
{
    GraphNode *w;
    QueueType q;
    int v, i;
    for (i = 0; i < g->n; i++) {
        visited[i] = FALSE;
        parent[i] = -1;
    }
    queue_init(&q);
    visited[s] = TRUE;
    enqueue(&q, s);
    while (!is_empty(&q)) {
        v = dequeue(&q);
        for (w = g->adj_list[v]; w; w = w->link) {
            if (!visited[w->vertex]) {
                visited[w->vertex] = TRUE;
                parent[w->vertex] = v;
                enqueue(&q, w->vertex);
            }
        }
    }
}

int print_path(int s, int t)
{
    int len;
    if (t == s) {
        printf("%c", 'A' + s);
        return 0;
    }
    len = print_path(s, parent[t]);
    printf(" -> %c", 'A' + t);
    return len + 1;
}

int main(void)
{
    FILE *fp;
    GraphType *g;
    int n, m, i, s, t, len;
    char a, b;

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
        fscanf(fp, " %c %c", &a, &b);
        insert_edge(g, a - 'A', b - 'A');
        insert_edge(g, b - 'A', a - 'A');
    }
    while (fscanf(fp, " %c %c", &a, &b) == 2) {
        s = a - 'A';
        t = b - 'A';
        bfs_path(g, s);
        printf("%c -> %c: ", a, b);
        if (!visited[t]) {
            printf("경로 없음\n");
            continue;
        }
        len = print_path(s, t);
        printf(" (간선 %d개)\n", len);
    }
    fclose(fp);

    free_graph(g);
    free(g);
    return 0;
}

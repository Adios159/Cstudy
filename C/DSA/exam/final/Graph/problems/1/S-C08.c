#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define true 1
#define false 0

typedef struct GraphNode {
    int vertex;
    struct GraphNode* link;
} GraphNode;

typedef struct GraphType {
    int n;
    GraphNode* list[MAX_VERTICES];
} GraphType;

int visited[MAX_VERTICES];
int edge_cnt = 0; // 신장 트리 간선 개수 누적용 전역 변수

void init(GraphType *g) {
    g->n = 0;
    for (int v = 0; v < MAX_VERTICES; v++) {
        g->list[v] = NULL;
        visited[v] = false; // 방문 배열도 함께 초기화
    }
}

void insert_vertex(GraphType *g, int v) {
    if (((g->n) + 1) > MAX_VERTICES) {
        fprintf(stderr, "VERTEX OVERFLOW!\n");
        return;
    }
    g->n++;
}

void insert_edge(GraphType *g, int u, int v) {
    if (u >= g->n || v >= g->n || u < 0 || v < 0) {
        fprintf(stderr, "NO EXIST VERTEX!\n");
        return;
    }

    GraphNode* node1 = (GraphNode*)malloc(sizeof(GraphNode));
    node1->vertex = v;
    node1->link = g->list[u];
    g->list[u] = node1;

    // 자기 루프가 아닐 때만 반대 방향 간선 추가
    if (u != v) {
        GraphNode* node2 = (GraphNode*)malloc(sizeof(GraphNode));
        node2->vertex = u;
        node2->link = g->list[v];
        g->list[v] = node2;
    }
}

void dfs(GraphType *g, int v) {
    visited[v] = true;
    for (GraphNode* w = g->list[v]; w != NULL; w = w->link) {
        if (!visited[w->vertex]) {
            printf("(%d, %d) ", v, w->vertex); // 현재 정점 v와 연결된 정점 출력
            edge_cnt++;
            dfs(g, w->vertex);
        }
    }
}

void free_graph(GraphType *g) {
    for (int i = 0; i < g->n; i++) {
        GraphNode* p = g->list[i];
        while (p != NULL) {
            GraphNode* temp = p;
            p = p->link;
            free(temp);
        }
    }
    free(g);
}

int main() {
    GraphType *g = (GraphType*)malloc(sizeof(GraphType));
    init(g);

    int edge, node, start, end;
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "파일을 열 수 없습니다.\n");
        free(g);
        return 1;
    }

    fscanf(fp, "%d %d", &node, &edge);
    for (int i = 0; i < node; i++) {
        insert_vertex(g, i);
    }
    for (int i = 0; i < edge; i++) {
        fscanf(fp, "%d %d", &start, &end);
        insert_edge(g, start, end);
    }
    fclose(fp); // 파일 닫기

    printf("신장 트리 간선: ");
    dfs(g, 0);
    printf("\n신장 트리 완성: 간선 %d개\n", edge_cnt);

    // 연결 그래프 여부 확인 (선택 사항)
    if (edge_cnt != g->n - 1) {
        printf("주의: 비연결 그래프이므로 신장 트리가 완성되지 않았습니다.\n");
    }

    free_graph(g);
    return 0;
}
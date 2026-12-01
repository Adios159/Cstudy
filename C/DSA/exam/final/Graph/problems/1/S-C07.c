/*
    1. 그래프 자료구조 코드(인접 리스트 버전)
    2. 파일 읽어와서 간선, 노드 삽입
    3. 쿼리 받아서 인접 리스트 탐색
    4. 가다가 끊기면 실패 도착하면 성공
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX_VERTICES 100

typedef struct GraphNode {
    int vertex;
    struct GraphNode* link;
} GraphNode;

typedef struct GraphType {
    int n;
    GraphNode* list[MAX_VERTICES];
} GraphType;

void init(GraphType *g) {
    int v = 0;
    g->n = 0;
    for(v = 0; v < MAX_VERTICES; v++) {
        g->list[v] = NULL;
    }
}

void insert_vertex(GraphType *g, int v) {
    if(((g->n) + 1) > MAX_VERTICES) {
        fprintf(stderr, "VERTEX OVERFLOW!");
        return;
    }
    g->n++;
}

// 단방향 간선 삽입: u -> v
void insert_directed_edge(GraphType *g, int u, int v) {
    GraphNode* node;
    if(u >= g->n || v >= g->n || u < 0 || v < 0) {
        fprintf(stderr, "No EXIST VERTEX!\n");
        return;
    }
    node = (GraphNode*)malloc(sizeof(GraphNode));

    node->vertex = v;
    node->link = g->list[u];
    g->list[u] = node;
}

void print_list(GraphType *g) {
    for(int i = 0; i < g->n; i++) {
        GraphNode* p = g->list[i];
        printf("list of edge #%d", i);
        while(p != NULL) {
            printf(" -> %d ", p->vertex);
            p = p->link;
        }
        printf("\n");
    }
}

bool dfs_path(GraphType *g, int curr, int end, bool visited[]) {
    if (curr == end) {
        return true; // 목적지 도착
    }
    
    visited[curr] = true; // 현재 정점 방문 처리
    
    // curr과 연결된 모든 인접 정점 순회
    for (GraphNode *node = g->list[curr]; node != NULL; node = node->link) {
        if (!visited[node->vertex]) {
            if (dfs_path(g, node->vertex, end, visited)) {
                return true;
            }
        }
    }
    
    return false; // 연결된 모든 길을 찾았으나 목적지에 도달 못함
}

// 메인 호출 함수
bool has_path(GraphType *g, int start, int end) {
    // 정점 개수(g->n)만큼 visited 배열 동적 할당 및 0(false) 초기화
    bool *visited = (bool *)calloc(g->n, sizeof(bool));
    if (visited == NULL) {
        return false; // 메모리 할당 실패 예외 처리
    }

    bool result = dfs_path(g, start, end, visited);
    
    free(visited); // 동적 할당 메모리 해제
    return result;
}

void free_graph(GraphType *g) {
    for (int i = 0; i < g->n; i++) {
        GraphNode *curr = g->list[i];
        while (curr != NULL) {
            GraphNode *temp = curr;
            curr = curr->link;
            free(temp);
        }
    }
    free(g);
}

int main(void) {
    FILE *fp = fopen("data.txt", "r");
    if(fp == NULL) {
        exit(1);
    }

    GraphType* g = (GraphType*)malloc(sizeof(GraphType));
    init(g);
    int node, ver, start, end;
    
    fscanf(fp, "%d %d", &node, &ver);
    for(int i = 0; i < node; i++) {
        insert_vertex(g, i);
    }
    for(int i = 0; i < ver; i++) {
        fscanf(fp, "%d %d", &start, &end);
        insert_directed_edge(g, start, end);
    }

    while(fscanf(fp, "%d %d", &start, &end) == 2) {
        bool result = has_path(g, start, end);
        printf("%d -> %d : %s \n", start, end, result ? "경로 있음" : "경로 없음");
    }

    fclose(fp);
    free_graph(g);
    return 0;
}
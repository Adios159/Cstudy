// data.txt에서 간선 정보(시작 정점, 도착 정점, 가중치)를 읽어 Kruskal 알고리즘으로 최소 비용 신장 트리를 구하는 프로그램이다.
// 간선을 가중치 오름차순으로 정렬한 뒤 Union-Find로 사이클이 생기지 않는 간선만 차례로 선택한다.
// 선택된 간선을 순서대로 출력하고 마지막에 최소 신장 트리의 총 가중치를 출력한다.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define MAX_EDGES 1000

typedef struct {
    int u, v, w;
} Edge;

Edge edges[MAX_EDGES];
int parent[MAX_VERTICES];

int find(int x) {
    if (parent[x] == x) return x;
    return parent[x] = find(parent[x]);
}

int unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return 0;
    parent[b] = a;
    return 1;
}

int cmp(const void* a, const void* b) {
    return ((Edge*)a)->w - ((Edge*)b)->w;
}

int main(void) {
    FILE* fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("data.txt 파일을 열 수 없습니다.\n");
        return 1;
    }

    int m = 0, n = 0;
    while (m < MAX_EDGES && fscanf(fp, "%d %d %d", &edges[m].u, &edges[m].v, &edges[m].w) == 3) {
        if (edges[m].u + 1 > n) n = edges[m].u + 1;
        if (edges[m].v + 1 > n) n = edges[m].v + 1;
        m++;
    }
    fclose(fp);

    for (int i = 0; i < n; i++) parent[i] = i;
    qsort(edges, m, sizeof(Edge), cmp);

    printf("[Kruskal] 선택된 간선\n");
    int cnt = 0, total = 0;
    for (int i = 0; i < m && cnt < n - 1; i++) {
        if (unite(edges[i].u, edges[i].v)) {
            printf("%d - %d : %d\n", edges[i].u, edges[i].v, edges[i].w);
            total += edges[i].w;
            cnt++;
        }
    }
    printf("최소 신장 트리 총 가중치: %d\n", total);
    return 0;
}

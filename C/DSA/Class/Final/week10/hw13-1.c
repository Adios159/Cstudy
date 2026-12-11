// data.txt에서 간선 정보(시작 정점, 도착 정점, 가중치)를 읽어 인접 행렬에 저장하고 Prim 알고리즘으로 최소 비용 신장 트리를 구하는 프로그램이다.
// 시작 정점 0에서 출발해 현재 트리와 연결된 간선 중 가중치가 가장 작은 정점을 하나씩 트리에 추가한다.
// 선택된 간선을 순서대로 출력하고 마지막에 최소 신장 트리의 총 가중치를 출력한다.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_VERTICES 100
#define INF 1000000000

int g[MAX_VERTICES][MAX_VERTICES];

int main(void) {
    FILE* fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("data.txt 파일을 열 수 없습니다.\n");
        return 1;
    }

    for (int i = 0; i < MAX_VERTICES; i++)
        for (int j = 0; j < MAX_VERTICES; j++)
            g[i][j] = INF;

    int n = 0, u, v, w;
    while (fscanf(fp, "%d %d %d", &u, &v, &w) == 3) {
        if (u < 0 || v < 0 || u >= MAX_VERTICES || v >= MAX_VERTICES) continue;
        g[u][v] = g[v][u] = w;
        if (u + 1 > n) n = u + 1;
        if (v + 1 > n) n = v + 1;
    }
    fclose(fp);

    int selected[MAX_VERTICES] = {0};
    int dist[MAX_VERTICES], from[MAX_VERTICES];
    for (int i = 0; i < n; i++) {
        dist[i] = g[0][i];
        from[i] = 0;
    }
    selected[0] = 1;

    printf("[Prim] 선택된 간선 (시작 정점 0)\n");
    int total = 0;
    for (int k = 1; k < n; k++) {
        int best = -1;
        for (int i = 0; i < n; i++)
            if (!selected[i] && (best == -1 || dist[i] < dist[best])) best = i;
        if (best == -1 || dist[best] == INF) {
            printf("그래프가 연결되어 있지 않습니다.\n");
            break;
        }
        selected[best] = 1;
        printf("%d - %d : %d\n", from[best], best, dist[best]);
        total += dist[best];
        for (int i = 0; i < n; i++)
            if (!selected[i] && g[best][i] < dist[i]) {
                dist[i] = g[best][i];
                from[i] = best;
            }
    }
    printf("최소 신장 트리 총 가중치: %d\n", total);
    return 0;
}

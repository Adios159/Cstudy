/* 간선의 두 정점을 Union-Find로 합친 뒤 남은 집합의 수와 가장 큰 집합의 크기를 구한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define MAX_VERTICES 50

int parent[MAX_VERTICES];
int sz[MAX_VERTICES];       /* 루트에서만 유효한 집합 크기 */
int printed[MAX_VERTICES];  /* 이미 출력한 성분의 루트 표시 */

int find(int x)
{
    if (parent[x] != x)
        parent[x] = find(parent[x]);   /* 경로 압축 */
    return parent[x];
}

void union_find(int u, int v)
{
    int a = find(u), b = find(v), t;
    if (a == b)
        return;
    if (sz[a] < sz[b]) {               /* 작은 트리를 큰 트리에 붙임 */
        t = a; a = b; b = t;
    }
    parent[b] = a;
    sz[a] += sz[b];
}

int main(void)
{
    FILE *fp;
    int n, m, i, j, u, v;
    int count = 0, best = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d %d", &n, &m);
    for (i = 0; i < n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d", &u, &v);
        union_find(u, v);                   /* 무방향이라 한 번만 */
    }
    fclose(fp);

    for (i = 0; i < n; i++) {
        int r = find(i);
        if (printed[r])
            continue;
        printed[r] = 1;
        count++;
        printf("성분 %d:", count);
        for (j = i; j < n; j++)
            if (find(j) == r)
                printf(" %d", j);
        printf(" (크기 %d)\n", sz[r]);
        if (sz[r] > best)
            best = sz[r];
    }
    printf("연결 성분 수: %d\n", count);
    printf("가장 큰 성분의 크기: %d\n", best);
    return 0;
}

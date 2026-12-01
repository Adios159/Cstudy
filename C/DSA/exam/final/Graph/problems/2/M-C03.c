#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 100

int parent[MAX_VERTICES];

void set_init(int n)
{
    int i;
    for (i = 0; i < n; i++)
        parent[i] = -1;
}

int set_find(int curr)
{
    while (parent[curr] != -1)
        curr = parent[curr];
    return curr;
}

void set_union(int a, int b)
{
    int root1 = set_find(a);
    int root2 = set_find(b);
    if (root1 != root2)
        parent[root1] = root2;
}

int main() {
    FILE *fp = fopen("data.txt", "r");
    if(fp == NULL) {
        exit(1);
    }

    int n, m, s, e;
    fscanf(fp, "%d %d", &n, &m);
    set_init(n);
    for(int i = 0; i < m; i++) {
        fscanf(fp, "%d %d", &s, &e);
        set_union(s, e);
    }

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (parent[i] != -1) continue;
        count++;
        printf("성분 %d:", count);
        for (int j = 0; j < n; j++)
            if (set_find(j) == i)
                printf(" %d", j);
        printf("\n");
    }
    printf("연결 성분의 수: %d\n", count);
    return 0;

}
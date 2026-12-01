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

void print_parent(int n)
{
    int i;
    printf("parent:");
    for (i = 0; i < n; i++)
        printf(" %d", parent[i]);
    printf("\n");
}

int main(void)
{
    FILE *fp;
    int n, m, i, a, b;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d %d", &n, &m);
    set_init(n);
    print_parent(n);
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d", &a, &b);
        printf("union(%d, %d)\n", a, b);
        set_union(a, b);
        print_parent(n);
    }
    fclose(fp);
    return 0;
}


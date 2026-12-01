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

int main(void) {
    FILE *fp = fopen("data.txt", "r");
    if(fp == NULL) {
        exit(1);
    }
    int n, m, s, e;
    char c;
    fscanf(fp, "%d %d", &n, &m);
    set_init(n);

    for(int i = 0; i < m; i++) {
        fscanf(fp, " %c %d %d", &c, &s, &e);
        switch(c) {
            case 'U':
                set_union(s, e);
                printf("결합: %d %d\n", s, e);
                break;
            case 'Q':
                int union1 = set_find(s);
                int union2 = set_find(e);
                if(union1 == union2) {
                    printf("질의 %d %d: 같은 집합\n", s, e);
                }
                else {
                    printf("질의 %d %d: 다른 집합\n", s, e);
                }
        }
    }

    fclose(fp);
    return 0;
}
/* data.txt의 첫 줄 n step, 정렬된 n개의 정수, 파일 끝까지의 탐색 키를 읽는다. step칸마다 색인 항목(블록 첫 키, 시작 위치)을 만들어 출력하고, 키마다 색인 순차 탐색의 결과와 색인 비교·블록 비교 횟수를 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100

typedef struct {
    int key;
    int pos;
} IndexEntry;

int build_index(int list[], int n, int step, IndexEntry index[])
{
    int i, m = 0;
    for (i = 0; i < n; i += step) {
        index[m].key = list[i];
        index[m].pos = i;
        m++;
    }
    return m;
}

int search_index(int list[], int n, IndexEntry index[], int m, int key, int *icmp, int *bcmp)
{
    int b, i, end;
    *icmp = 0;
    *bcmp = 0;
    if (key < list[0] || key > list[n - 1]) return -1;
    for (b = 0; b + 1 < m; b++) {
        (*icmp)++;
        if (index[b + 1].key > key) break;
    }
    end = (b + 1 < m) ? index[b + 1].pos : n;
    for (i = index[b].pos; i < end; i++) {
        (*bcmp)++;
        if (list[i] == key) return i;
    }
    return -1;
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE];
    IndexEntry index[MAX_SIZE];
    int n, step, m, i, key, idx, icmp, bcmp;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d %d", &n, &step) != 2 || n > MAX_SIZE || step < 1) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &list[i]);

    m = build_index(list, n, step, index);
    printf("index table:");
    for (i = 0; i < m; i++)
        printf(" (%d,%d)", index[i].key, index[i].pos);
    printf("\n");

    while (fscanf(fp, "%d", &key) == 1) {
        idx = search_index(list, n, index, m, key, &icmp, &bcmp);
        printf("key %d -> index %d, index compares %d, block compares %d, total %d\n", key, idx, icmp, bcmp, icmp + bcmp);
    }
    fclose(fp);
    return 0;
}

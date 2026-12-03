/* 셸 정렬에서 gap 수열 세 가지(n/2 반복, 3x+1)와 일반 삽입 정렬(gap 1 하나)의
   비교 횟수를 data.txt의 같은 입력으로 비교한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int comp;

void inc_insertion_sort(int list[], int first, int last, int gap)
{
    int i, j, key;
    for (i = first + gap; i <= last; i = i + gap) {
        key = list[i];
        for (j = i - gap; j >= first; j = j - gap) {
            comp++;
            if (key < list[j]) list[j + gap] = list[j];
            else break;
        }
        list[j + gap] = key;
    }
}

void shell_half(int list[], int n)
{
    int i, gap;
    printf("n/2 수열:");
    for (gap = n / 2; gap > 0; gap = gap / 2) {
        printf(" %d", gap);
        for (i = 0; i < gap; i++)
            inc_insertion_sort(list, i, n - 1, gap);
    }
    printf("\n");
}

void shell_3x1(int list[], int n)
{
    int i, gap;
    gap = 1;
    while (gap < n / 3)
        gap = 3 * gap + 1;
    printf("3x+1 수열:");
    for (; gap > 0; gap = gap / 3) {
        printf(" %d", gap);
        for (i = 0; i < gap; i++)
            inc_insertion_sort(list, i, n - 1, gap);
    }
    printf("\n");
}

int main(void)
{
    FILE *fp;
    int src[MAX_SIZE], a[MAX_SIZE];
    int n, i;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1 || n > MAX_SIZE) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &src[i]);
    fclose(fp);

    for (i = 0; i < n; i++) a[i] = src[i];
    comp = 0;
    shell_half(a, n);
    printf("  비교 %d회\n", comp);

    for (i = 0; i < n; i++) a[i] = src[i];
    comp = 0;
    shell_3x1(a, n);
    printf("  비교 %d회\n", comp);

    for (i = 0; i < n; i++) a[i] = src[i];
    comp = 0;
    inc_insertion_sort(a, 0, n - 1, 1);
    printf("삽입 정렬 (gap 1)\n  비교 %d회\n", comp);
    return 0;
}

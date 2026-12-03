/* data.txt의 여러 데이터 줄(개수 + 값들)에 대해 삽입 정렬과 교재식 셸 정렬의
   원소 이동 횟수를 비교한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int move;

void inc_insertion_sort(int list[], int first, int last, int gap)
{
    int i, j, key;
    for (i = first + gap; i <= last; i = i + gap) {
        key = list[i];
        for (j = i - gap; j >= first && key < list[j]; j = j - gap) {
            list[j + gap] = list[j];
            move++;
        }
        list[j + gap] = key;
    }
}

void shell_sort(int list[], int n)
{
    int i, gap;
    for (gap = n / 2; gap > 0; gap = gap / 2) {
        if ((gap % 2) == 0) gap++;
        for (i = 0; i < gap; i++)
            inc_insertion_sort(list, i, n - 1, gap);
    }
}

int main(void)
{
    FILE *fp;
    int src[MAX_SIZE], a[MAX_SIZE];
    int n, i, k = 0, ins, shl;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (fscanf(fp, "%d", &n) == 1 && n <= MAX_SIZE) {
        for (i = 0; i < n; i++)
            fscanf(fp, "%d", &src[i]);
        k++;

        for (i = 0; i < n; i++) a[i] = src[i];
        move = 0;
        inc_insertion_sort(a, 0, n - 1, 1);
        ins = move;

        for (i = 0; i < n; i++) a[i] = src[i];
        move = 0;
        shell_sort(a, n);
        shl = move;

        printf("case %d (n=%d): 삽입 이동 %d, 셸 이동 %d", k, n, ins, shl);
        if (shl < ins) printf(" -> 셸 정렬이 %d회 적음\n", ins - shl);
        else if (shl > ins) printf(" -> 셸 정렬이 %d회 많음\n", shl - ins);
        else printf(" -> 같음\n");
    }
    fclose(fp);
    return 0;
}

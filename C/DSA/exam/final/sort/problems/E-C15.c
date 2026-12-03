/* 셸 정렬의 gap 수열을 n/2 그대로 줄이는 방식과 교재의 gap++ 방식으로 비교한다.
   gap별 비교 횟수와 gap 수열, 총 비교 횟수를 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void print_list(int list[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", list[i]);
    printf("\n");
}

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

int shell_sort(int list[], int n, int fix)
{
    int i, gap, total = 0, before;
    for (gap = n / 2; gap > 0; gap = gap / 2) {
        if (fix && (gap % 2) == 0) gap++;
        before = comp;
        for (i = 0; i < gap; i++)
            inc_insertion_sort(list, i, n - 1, gap);
        printf("  gap=%d 비교=%d\n", gap, comp - before);
        total += comp - before;
    }
    return total;
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE], copy[MAX_SIZE];
    int n, i, t1, t2;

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
        fscanf(fp, "%d", &list[i]);
    fclose(fp);
    for (i = 0; i < n; i++) copy[i] = list[i];

    comp = 0;
    printf("[n/2 그대로]\n");
    t1 = shell_sort(list, n, 0);
    printf("  합계 %d\n", t1);

    comp = 0;
    printf("[짝수면 gap++]\n");
    t2 = shell_sort(copy, n, 1);
    printf("  합계 %d\n", t2);

    printf("결과: ");
    print_list(copy, n);
    return 0;
}

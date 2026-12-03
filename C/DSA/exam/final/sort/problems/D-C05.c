/* data.txt에는 테스트 케이스 수 T가 있고, 이어서 T개의 줄에 "n a1 a2 ... an"이 저장되어 있다.
   각 케이스마다 합병 정렬을 수행하며 원소 비교 횟수와 보조 배열로의 이동 횟수를 센다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100

int sorted[MAX_SIZE];
int cmp_count, move_count;

void merge(int list[], int left, int mid, int right)
{
    int i, j, k, l;

    i = left;
    j = mid + 1;
    k = left;
    while (i <= mid && j <= right) {
        cmp_count++;
        if (list[i] <= list[j])
            sorted[k++] = list[i++];
        else
            sorted[k++] = list[j++];
        move_count++;
    }
    while (i <= mid) {
        sorted[k++] = list[i++];
        move_count++;
    }
    while (j <= right) {
        sorted[k++] = list[j++];
        move_count++;
    }
    for (l = left; l <= right; l++)
        list[l] = sorted[l];
}

void merge_sort(int list[], int left, int right)
{
    int mid;
    if (left < right) {
        mid = (left + right) / 2;
        merge_sort(list, left, mid);
        merge_sort(list, mid + 1, right);
        merge(list, left, mid, right);
    }
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE];
    int t, c, n, i;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &t) != 1) {
        fclose(fp);
        return 1;
    }
    for (c = 1; c <= t; c++) {
        if (fscanf(fp, "%d", &n) != 1 || n <= 0 || n > MAX_SIZE)
            break;
        for (i = 0; i < n; i++)
            fscanf(fp, "%d", &list[i]);
        cmp_count = 0;
        move_count = 0;
        merge_sort(list, 0, n - 1);
        printf("case %d: n=%d comparisons=%d moves=%d\n", c, n, cmp_count, move_count);
    }
    fclose(fp);
    return 0;
}

/* data.txt의 첫 줄 n만큼 list와 보조 배열 tmp를 malloc으로 한 번씩만 할당하고
   합병 정렬한다. 전역 배열 sorted 대신 tmp를 인자로 넘긴다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

void merge(int list[], int tmp[], int left, int mid, int right)
{
    int i, j, k, l;

    i = left;
    j = mid + 1;
    k = left;
    while (i <= mid && j <= right) {
        if (list[i] <= list[j])
            tmp[k++] = list[i++];
        else
            tmp[k++] = list[j++];
    }
    if (i > mid)
        for (l = j; l <= right; l++)
            tmp[k++] = list[l];
    else
        for (l = i; l <= mid; l++)
            tmp[k++] = list[l];
    for (l = left; l <= right; l++)
        list[l] = tmp[l];
}

void merge_sort(int list[], int tmp[], int left, int right)
{
    int mid;
    if (left < right) {
        mid = (left + right) / 2;
        merge_sort(list, tmp, left, mid);
        merge_sort(list, tmp, mid + 1, right);
        merge(list, tmp, left, mid, right);
    }
}

int main(void)
{
    FILE *fp;
    int *list, *tmp;
    int n, i, ok = 1;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1 || n <= 0) {
        fclose(fp);
        return 1;
    }
    list = (int *)malloc(sizeof(int) * n);
    tmp = (int *)malloc(sizeof(int) * n);
    if (list == NULL || tmp == NULL) {
        free(list);
        free(tmp);
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &list[i]);
    fclose(fp);

    merge_sort(list, tmp, 0, n - 1);

    printf("n=%d, 보조 배열 크기=%d바이트\n", n, (int)(sizeof(int) * n));
    printf("sorted:");
    for (i = 0; i < n; i++)
        printf(" %d", list[i]);
    printf("\n");
    for (i = 0; i + 1 < n; i++)
        if (list[i] > list[i + 1])
            ok = 0;
    printf("확인: %s\n", ok ? "오름차순" : "오류");

    free(list);
    free(tmp);
    return 0;
}

/* 재귀 없이 구간 길이를 1, 2, 4, ...로 두 배씩 늘려 가며 인접한 구간끼리 합병하는
   반복(bottom-up) 합병 정렬이다. 패스가 끝날 때마다 배열을 출력하고 패스 수를 센다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100

int sorted[MAX_SIZE];

void merge(int list[], int left, int mid, int right)
{
    int i, j, k, l;

    i = left;
    j = mid + 1;
    k = left;
    while (i <= mid && j <= right) {
        if (list[i] <= list[j])
            sorted[k++] = list[i++];
        else
            sorted[k++] = list[j++];
    }
    while (i <= mid)
        sorted[k++] = list[i++];
    while (j <= right)
        sorted[k++] = list[j++];
    for (l = left; l <= right; l++)
        list[l] = sorted[l];
}

int merge_sort_iter(int list[], int n)
{
    int width, left, mid, right, passes = 0, i;

    for (width = 1; width < n; width *= 2) {
        for (left = 0; left < n - width; left += 2 * width) {
            mid = left + width - 1;
            right = left + 2 * width - 1;
            if (right > n - 1)
                right = n - 1;
            merge(list, left, mid, right);
        }
        passes++;
        printf("width %d:", width);
        for (i = 0; i < n; i++)
            printf(" %d", list[i]);
        printf("\n");
    }
    return passes;
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE];
    int n, i, passes;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1 || n <= 0 || n > MAX_SIZE) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &list[i]);
    fclose(fp);

    printf("input:");
    for (i = 0; i < n; i++)
        printf(" %d", list[i]);
    printf("\n");
    passes = merge_sort_iter(list, n);
    printf("passes: %d\n", passes);
    return 0;
}

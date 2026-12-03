/* data.txt의 첫 줄은 n, 둘째 줄은 n개의 정수, 셋째 줄은 질의 수 q, 넷째 줄은 q개의 k이다.
   각 질의마다 퀵 정렬의 partition을 이용하는 quick select로 k번째로 작은 수(1부터 센다)를 구한다.
   피벗이 k번째 위치에 놓이면 바로 끝내고, 아니면 k가 있는 쪽 구간만 계속 처리한다.
   원본 배열을 복사해서 사용하며 partition 호출 횟수도 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t) )

int partition(int list[], int left, int right)
{
    int pivot, temp;
    int low, high;

    low = left;
    high = right + 1;
    pivot = list[left];
    do {
        do
            low++;
        while (low <= right && list[low] < pivot);
        do
            high--;
        while (list[high] > pivot);
        if (low < high) SWAP(list[low], list[high], temp);
    } while (low < high);
    SWAP(list[left], list[high], temp);
    return high;
}

int quick_select(int list[], int n, int k, int *calls)
{
    int left = 0, right = n - 1, q;

    *calls = 0;
    while (left < right) {
        q = partition(list, left, right);
        (*calls)++;
        if (q == k)
            return list[q];
        if (k < q)
            right = q - 1;
        else
            left = q + 1;
    }
    return list[k];
}

int main(void)
{
    FILE *fp;
    int *list, *work;
    int n, q, i, j, k, calls;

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
    work = (int *)malloc(sizeof(int) * n);
    if (list == NULL || work == NULL) {
        free(list);
        free(work);
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &list[i]);
    if (fscanf(fp, "%d", &q) != 1)
        q = 0;
    for (j = 0; j < q; j++) {
        if (fscanf(fp, "%d", &k) != 1)
            break;
        if (k < 1 || k > n) {
            printf("k=%d: 범위 오류\n", k);
            continue;
        }
        for (i = 0; i < n; i++)
            work[i] = list[i];
        i = quick_select(work, n, k - 1, &calls);
        printf("k=%d: %d (partition %d회)\n", k, i, calls);
    }
    fclose(fp);

    free(list);
    free(work);
    return 0;
}

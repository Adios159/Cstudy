/* 합병 정렬을 이용해 O(n log n)으로 역순 쌍(inversion)의 개수를 센다.
   i < j 이면서 list[i] > list[j] 인 쌍의 수이며, 같은 값은 역순 쌍이 아니다.
   O(n^2) 이중 반복문 결과와 비교하여 검증한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100

int sorted[MAX_SIZE];

long long merge_count(int list[], int left, int mid, int right)
{
    int i, j, k, l;
    long long inv = 0;

    i = left;
    j = mid + 1;
    k = left;
    while (i <= mid && j <= right) {
        if (list[i] <= list[j]) {
            sorted[k++] = list[i++];
        }
        else {
            inv += mid - i + 1;
            sorted[k++] = list[j++];
        }
    }
    while (i <= mid)
        sorted[k++] = list[i++];
    while (j <= right)
        sorted[k++] = list[j++];
    for (l = left; l <= right; l++)
        list[l] = sorted[l];
    return inv;
}

long long sort_count(int list[], int left, int right)
{
    int mid;
    long long inv = 0;

    if (left >= right)
        return 0;
    mid = (left + right) / 2;
    inv += sort_count(list, left, mid);
    inv += sort_count(list, mid + 1, right);
    inv += merge_count(list, left, mid, right);
    return inv;
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE];
    int n, i, j;
    long long brute = 0, fast;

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

    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (list[i] > list[j])
                brute++;

    fast = sort_count(list, 0, n - 1);
    printf("inversions (merge): %lld\n", fast);
    printf("inversions (brute): %lld\n", brute);
    printf("sorted:");
    for (i = 0; i < n; i++)
        printf(" %d", list[i]);
    printf("\n");
    return 0;
}

/* 피벗을 list[left]로 잡는 기본 퀵 정렬과, left/mid/right 세 값의 중간값을 피벗으로 쓰는
   중간값-3(median of three) 퀵 정렬의 비교 횟수를 비교한다.
   data.txt는 첫 줄이 케이스 수 T이고 이어서 T개의 줄에 "n a1 ... an"이 있다.
   중간값을 고르기 위한 3번의 비교도 비교 횟수에 포함한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100
#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t) )

int cmp_count;

void median_to_left(int list[], int left, int right)
{
    int mid = (left + right) / 2;
    int temp;

    cmp_count++;
    if (list[left] > list[mid]) SWAP(list[left], list[mid], temp);
    cmp_count++;
    if (list[mid] > list[right]) SWAP(list[mid], list[right], temp);
    cmp_count++;
    if (list[left] > list[mid]) SWAP(list[left], list[mid], temp);
    SWAP(list[left], list[mid], temp);
}

int partition(int list[], int left, int right)
{
    int pivot, temp;
    int low, high;

    low = left;
    high = right + 1;
    pivot = list[left];
    do {
        low++;
        while (low <= right) {
            cmp_count++;
            if (list[low] < pivot) low++;
            else break;
        }
        high--;
        for (;;) {
            cmp_count++;
            if (list[high] > pivot) high--;
            else break;
        }
        if (low < high) SWAP(list[low], list[high], temp);
    } while (low < high);
    SWAP(list[left], list[high], temp);
    return high;
}

void quick_sort(int list[], int left, int right, int use_median)
{
    int q;
    if (left < right) {
        if (use_median && right - left >= 2)
            median_to_left(list, left, right);
        q = partition(list, left, right);
        quick_sort(list, left, q - 1, use_median);
        quick_sort(list, q + 1, right, use_median);
    }
}

int main(void)
{
    FILE *fp;
    int a[MAX_SIZE], b[MAX_SIZE];
    int t, c, n, i, basic, median;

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
        for (i = 0; i < n; i++) {
            fscanf(fp, "%d", &a[i]);
            b[i] = a[i];
        }
        cmp_count = 0;
        quick_sort(a, 0, n - 1, 0);
        basic = cmp_count;
        cmp_count = 0;
        quick_sort(b, 0, n - 1, 1);
        median = cmp_count;
        printf("case %d: n=%d basic=%d median3=%d\n", c, n, basic, median);
    }
    fclose(fp);
    return 0;
}

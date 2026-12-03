/* data.txt에는 테스트 케이스 수 T가 있고, 이어서 T개의 줄에 "n a1 ... an"이 저장되어 있다.
   퀵 정렬 중 partition 안에서 일어나는 원소 비교(list[low] < pivot, list[high] > pivot) 횟수와
   교환(SWAP, 피벗 제자리 교환 포함) 횟수를 케이스마다 센다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100
#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t) )

int cmp_count, swap_count;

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
        if (low < high) {
            SWAP(list[low], list[high], temp);
            swap_count++;
        }
    } while (low < high);
    SWAP(list[left], list[high], temp);
    swap_count++;
    return high;
}

void quick_sort(int list[], int left, int right)
{
    int q;
    if (left < right) {
        q = partition(list, left, right);
        quick_sort(list, left, q - 1);
        quick_sort(list, q + 1, right);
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
        swap_count = 0;
        quick_sort(list, 0, n - 1);
        printf("case %d: n=%d comparisons=%d swaps=%d\n", c, n, cmp_count, swap_count);
    }
    fclose(fp);
    return 0;
}

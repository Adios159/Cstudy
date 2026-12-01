/* data.txt의 첫 줄 n과 n개의 정수를 읽어 교재의 quick_sort/partition으로 정렬한다.
   partition이 끝날 때마다 피벗 값, 피벗의 최종 위치, 구간, 배열 전체를 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100
#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t) )

int total;

void print_list(int list[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", list[i]);
    printf("\n");
}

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

void quick_sort(int list[], int left, int right)
{
    if (left < right) {
        int q = partition(list, left, right);
        printf("pivot %d -> [%d], range [%d..%d]: ", list[q], q, left, right);
        print_list(list, total);
        quick_sort(list, left, q - 1);
        quick_sort(list, q + 1, right);
    }
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE];
    int n, i;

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

    total = n;
    printf("before: ");
    print_list(list, n);
    quick_sort(list, 0, n - 1);
    printf("after: ");
    print_list(list, n);
    return 0;
}

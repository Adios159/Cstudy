/* data.txt에는 실수가 파일 끝까지 저장되어 있다. 모두 읽어 퀵 정렬로 내림차순 정렬한다.
   partition의 비교 방향만 반대로 바꾼 것이며, 결과는 소수점 첫째 자리까지 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100
#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t) )

int partition(double list[], int left, int right)
{
    double pivot, temp;
    int low, high;

    low = left;
    high = right + 1;
    pivot = list[left];
    do {
        do
            low++;
        while (low <= right && list[low] > pivot);
        do
            high--;
        while (list[high] < pivot);
        if (low < high) SWAP(list[low], list[high], temp);
    } while (low < high);
    SWAP(list[left], list[high], temp);
    return high;
}

void quick_sort(double list[], int left, int right)
{
    if (left < right) {
        int q = partition(list, left, right);
        quick_sort(list, left, q - 1);
        quick_sort(list, q + 1, right);
    }
}

int main(void)
{
    FILE *fp;
    double list[MAX_SIZE];
    int n = 0, i;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (n < MAX_SIZE && fscanf(fp, "%lf", &list[n]) == 1)
        n++;
    fclose(fp);

    quick_sort(list, 0, n - 1);
    printf("%d개 (내림차순)\n", n);
    for (i = 0; i < n; i++) {
        if (i > 0) printf(" ");
        printf("%.1f", list[i]);
    }
    printf("\n");
    return 0;
}

// data2.txt에서 정수 데이터를 읽어 퀵 정렬(Quick Sort)로 정렬하는 프로그램이다.
// 첫 원소를 피벗으로 삼아 분할(partition)하며 pivot, low/high 값, 스왑 과정을 단계별로 출력한다.
// 정렬 전 리스트와 정렬된 리스트를 출력한다.
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define SWAP(x, y, t) ((t) = (x), (x) = (y), (y) = (t))

int n = 0;

void print_list(int list[], int left, int right) {
    printf("[");
    for (int i = left; i <= right; i++) printf("%d >", list[i]);
    printf("]\n");
}

int partition(int list[], int left, int right) {
    int pivot, temp;
    int low, high;

    low = left;
    high = right + 1;
    pivot = list[left];
    printf("\n-Pivot : %d-\n", pivot);
    do {
        do low++;
        while (low <= right && list[low] < pivot);
        do high--;
        while (high >= left && list[high] > pivot);

        printf("Low:%d High:%d   ", list[low <= right ? low : right], list[high]);
        print_list(list, 0, n - 1);
        if (low < high) {
            printf("%d와 %d스왑\n", list[low], list[high]);
            SWAP(list[low], list[high], temp);
            print_list(list, 0, n - 1);
        }
    } while (low < high);
    SWAP(list[left], list[high], temp);
    return high;
}

void quick_sort(int list[], int left, int right) {
    if (left < right) {
        int q = partition(list, left, right);
        quick_sort(list, left, q - 1);
        quick_sort(list, q + 1, right);
    }
}

void print_all(int list[], int n) {
    for (int i = 0; i < n; i++) printf("%d >", list[i]);
    printf("\n");
}

int main(void) {
    int list[MAX_SIZE];

    FILE *fp = fopen("data2.txt", "r");
    if (fp == NULL) {
        printf("data2.txt 파일을 열 수 없습니다.\n");
        exit(1);
    }
    while (n < MAX_SIZE && fscanf(fp, "%d", &list[n]) == 1)
        n++;
    fclose(fp);

    printf("정렬전 리스트 >\n");
    print_all(list, n);

    quick_sort(list, 0, n - 1);

    printf("\n정렬된 리스트 >\n");
    print_all(list, n);
    return 0;
}

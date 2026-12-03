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

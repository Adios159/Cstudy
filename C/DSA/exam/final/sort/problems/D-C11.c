/* data.txt의 배열 전체(0..n-1)에 대해 partition을 딱 한 번만 수행한다.
   교환이 일어날 때마다 low, high 위치와 배열을 출력하고, 마지막에 피벗 위치와
   왼쪽/오른쪽 부분 배열을 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100
#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t) )

void print_range(int list[], int a, int b)
{
    int i;
    if (a > b) {
        printf("(empty)");
        return;
    }
    for (i = a; i <= b; i++) {
        if (i > a) printf(" ");
        printf("%d", list[i]);
    }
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
        if (low < high) {
            SWAP(list[low], list[high], temp);
            printf("swap low=%d high=%d: ", low, high);
            print_range(list, left, right);
            printf("\n");
        }
    } while (low < high);
    SWAP(list[left], list[high], temp);
    return high;
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE];
    int n, i, q, pivot;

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

    pivot = list[0];
    printf("pivot = %d\n", pivot);
    q = partition(list, 0, n - 1);
    printf("final: ");
    print_range(list, 0, n - 1);
    printf("\n");
    printf("pivot index = %d\n", q);
    printf("left : ");
    print_range(list, 0, q - 1);
    printf("\n");
    printf("right: ");
    print_range(list, q + 1, n - 1);
    printf("\n");
    return 0;
}

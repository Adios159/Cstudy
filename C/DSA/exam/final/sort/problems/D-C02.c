/* data.txt에서 파일 끝까지 정수를 읽어 합병 정렬한다.
   merge가 일어날 때마다 구간, 왼쪽 부분, 오른쪽 부분, 합쳐진 결과를 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100

int sorted[MAX_SIZE];

void print_range(int list[], int a, int b)
{
    int i;
    for (i = a; i <= b; i++) {
        if (i > a) printf(" ");
        printf("%d", list[i]);
    }
}

void merge(int list[], int left, int mid, int right)
{
    int i, j, k, l;
    printf("merge [%d..%d] mid=%d: L=[", left, right, mid);
    print_range(list, left, mid);
    printf("] R=[");
    print_range(list, mid + 1, right);
    printf("]");
    i = left;
    j = mid + 1;
    k = left;
    while (i <= mid && j <= right) {
        if (list[i] <= list[j])
            sorted[k++] = list[i++];
        else
            sorted[k++] = list[j++];
    }
    if (i > mid)
        for (l = j; l <= right; l++)
            sorted[k++] = list[l];
    else
        for (l = i; l <= mid; l++)
            sorted[k++] = list[l];
    for (l = left; l <= right; l++)
        list[l] = sorted[l];
    printf(" -> [");
    print_range(list, left, right);
    printf("]\n");
}

void merge_sort(int list[], int left, int right)
{
    int mid;
    if (left < right) {
        mid = (left + right) / 2;
        merge_sort(list, left, mid);
        merge_sort(list, mid + 1, right);
        merge(list, left, mid, right);
    }
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE];
    int n = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (n < MAX_SIZE && fscanf(fp, "%d", &list[n]) == 1)
        n++;
    fclose(fp);

    merge_sort(list, 0, n - 1);
    printf("result: ");
    print_range(list, 0, n - 1);
    printf("\n");
    return 0;
}

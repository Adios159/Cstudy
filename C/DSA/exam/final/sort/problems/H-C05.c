/*
 * data.txt의 n개 정수를 동적 배열에 읽어 배열 안에서 제자리 히프 정렬(0-based)한다.
 * 아래에서 위로 heapify하여 최대 히프를 만든 직후의 배열과,
 * 최댓값을 뒤로 보낼 때마다의 배열 상태를 출력한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t) )

void print_list(const char *label, int a[], int n)
{
    int i;
    printf("%s:", label);
    for (i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\n");
}

void adjust(int a[], int root, int n)
{
    int child, temp;
    temp = a[root];
    child = 2 * root + 1;
    while (child < n) {
        if (child + 1 < n && a[child] < a[child + 1])
            child++;
        if (temp >= a[child]) break;
        a[(child - 1) / 2] = a[child];
        child = 2 * child + 1;
    }
    a[(child - 1) / 2] = temp;
}

void heap_sort(int a[], int n)
{
    int i, temp;
    char label[32];
    for (i = n / 2 - 1; i >= 0; i--)
        adjust(a, i, n);
    print_list("build", a, n);
    for (i = n - 1; i > 0; i--) {
        SWAP(a[0], a[i], temp);
        adjust(a, 0, i);
        snprintf(label, sizeof(label), "pass %d", n - i);
        print_list(label, a, n);
    }
}

int main(void)
{
    FILE *fp;
    int *a;
    int n, i;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1 || n <= 0) {
        fclose(fp);
        return 1;
    }
    a = (int *)malloc(sizeof(int) * n);
    if (a == NULL) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &a[i]);
    fclose(fp);

    heap_sort(a, n);
    print_list("sorted", a, n);
    free(a);
    return 0;
}

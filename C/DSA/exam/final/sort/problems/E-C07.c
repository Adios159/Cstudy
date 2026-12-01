/* data.txt에 들어 있는 여러 데이터 줄(개수 + 값들)을 파일 끝까지 읽어
   선택·삽입·버블(조기 종료) 정렬의 비교 횟수를 비교한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t) )

int selection_cmp(int list[], int n)
{
    int i, j, least, temp, cmp = 0;
    for (i = 0; i < n - 1; i++) {
        least = i;
        for (j = i + 1; j < n; j++) {
            cmp++;
            if (list[j] < list[least]) least = j;
        }
        SWAP(list[i], list[least], temp);
    }
    return cmp;
}

int insertion_cmp(int list[], int n)
{
    int i, j, key, cmp = 0;
    for (i = 1; i < n; i++) {
        key = list[i];
        j = i - 1;
        while (j >= 0) {
            cmp++;
            if (list[j] > key) {
                list[j + 1] = list[j];
                j--;
            }
            else break;
        }
        list[j + 1] = key;
    }
    return cmp;
}

int bubble_cmp(int list[], int n)
{
    int i, j, temp, flag, cmp = 0;
    for (i = n - 1; i > 0; i--) {
        flag = 0;
        for (j = 0; j < i; j++) {
            cmp++;
            if (list[j] > list[j + 1]) {
                SWAP(list[j], list[j + 1], temp);
                flag = 1;
            }
        }
        if (flag == 0) break;
    }
    return cmp;
}

int main(void)
{
    FILE *fp;
    int src[MAX_SIZE], a[MAX_SIZE];
    int n, i, line = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (fscanf(fp, "%d", &n) == 1 && n <= MAX_SIZE) {
        for (i = 0; i < n; i++)
            fscanf(fp, "%d", &src[i]);
        line++;
        printf("data %d (n=%d)\n", line, n);
        for (i = 0; i < n; i++) a[i] = src[i];
        printf("  선택 %d\n", selection_cmp(a, n));
        for (i = 0; i < n; i++) a[i] = src[i];
        printf("  삽입 %d\n", insertion_cmp(a, n));
        for (i = 0; i < n; i++) a[i] = src[i];
        printf("  버블 %d\n", bubble_cmp(a, n));
    }
    fclose(fp);
    return 0;
}

/* data.txt에서 n개의 정수와 q개의 탐색 키를 읽어, 기본 순차 탐색과 보초법 순차 탐색의 결과·키 비교 횟수·범위 검사 횟수를 키마다 출력하고 마지막에 두 방법의 총 검사 횟수를 비교한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100

int seq_search(int list[], int n, int key, int *cmp, int *bound)
{
    int i;
    *cmp = 0;
    *bound = 0;
    for (i = 0; i < n; i++) {
        (*bound)++;
        (*cmp)++;
        if (list[i] == key) 
            return i;
    }
    (*bound)++;
    return -1;
}

int seq_search_sentinel(int list[], int n, int key, int *cmp)
{
    int i = 0;
    *cmp = 0;
    list[n] = key;
    while (1) {
        (*cmp)++;
        if (list[i] == key) 
            break;
        i++;
    }
    return (i == n) ? -1 : i;
}

int main(void)
{
    FILE *fp;
    int list[MAX_SIZE + 1];
    int n, q, i, key, r1, r2;
    int c1, b1, c2;
    int total1 = 0, total2 = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1 || n > MAX_SIZE) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &list[i]);
    fscanf(fp, "%d", &q);

    for (i = 0; i < q; i++) {
        fscanf(fp, "%d", &key);
        r1 = seq_search(list, n, key, &c1, &b1);
        r2 = seq_search_sentinel(list, n, key, &c2);
        printf("key %d: basic idx %d cmp %d bound %d | sentinel idx %d cmp %d\n", key, r1, c1, b1, r2, c2);
        total1 += c1 + b1;
        total2 += c2;
    }
    fclose(fp);

    printf("total checks: basic %d, sentinel %d\n", total1, total2);
    return 0;
}

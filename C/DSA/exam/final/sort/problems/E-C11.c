/* data.txt의 정수를 파일 끝까지 읽으면서 하나씩 정렬된 배열에 삽입 정렬 방식으로
   넣는다. 이미 있는 값이면 넣지 않고 중복 횟수만 센다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void print_list(int list[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", list[i]);
    printf("\n");
}

int insert_unique(int a[], int m, int x, int *dup)
{
    int j, k;
    j = m - 1;
    while (j >= 0 && a[j] > x)
        j--;
    if (j >= 0 && a[j] == x) {
        (*dup)++;
        return m;
    }
    for (k = m - 1; k > j; k--)
        a[k + 1] = a[k];
    a[j + 1] = x;
    return m + 1;
}

int main(void)
{
    FILE *fp;
    int a[MAX_SIZE];
    int m = 0, x, dup = 0, before;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (m < MAX_SIZE && fscanf(fp, "%d", &x) == 1) {
        before = m;
        m = insert_unique(a, m, x, &dup);
        if (m == before)
            printf("insert %d: 중복\n", x);
        else {
            printf("insert %d: ", x);
            print_list(a, m);
        }
    }
    fclose(fp);

    printf("중복 제거 결과: ");
    print_list(a, m);
    printf("개수: %d, 중복: %d\n", m, dup);
    return 0;
}

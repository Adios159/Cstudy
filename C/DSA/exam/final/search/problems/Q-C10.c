/* data.txt에서 n과 오름차순으로 정렬된 서로 다른 n개의 정수를 전역 배열 list에 읽고, 파일 끝까지 읽은 키마다 강의 코드 방식의 보간 탐색(float 연산, 반복 조건 list[high] >= key && key > list[low])을 하면서 low/high/j 계산 결과를 한 줄씩 출력한다. 반복이 끝나면 list[low] == key를 한 번 더 확인해 결과를 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100

int list[MAX_SIZE];

int interpol_search(int key, int n, int *probes)
{
    int low, high, j;
    low = 0;
    high = n - 1;
    *probes = 0;
    while ((list[high] >= key) && (key > list[low])) {
        j = ((float)(key - list[low]) / (list[high] - list[low]) * (high - low)) + low;
        (*probes)++;
        printf("  low=%d high=%d j=%d list[j]=%d\n", low, high, j, list[j]);
        if (key > list[j]) low = j + 1;
        else if (key < list[j]) high = j - 1;
        else low = j;
    }
    printf("  loop end: low=%d high=%d, list[low]=%d\n", low, high, list[low]);
    if (list[low] == key) return (low);
    else return -1;
}

int main(void)
{
    FILE *fp;
    int n, i, key, idx, probes;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1 || n < 1 || n > MAX_SIZE) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &list[i]);

    while (fscanf(fp, "%d", &key) == 1) {
        printf("key %d\n", key);
        idx = interpol_search(key, n, &probes);
        if (idx >= 0)
            printf("  found at index %d (%d probes + final check)\n", idx, probes);
        else
            printf("  not found (%d probes + final check)\n", probes);
    }
    fclose(fp);
    return 0;
}

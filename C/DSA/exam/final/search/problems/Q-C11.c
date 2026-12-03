/* data.txt에서 테스트 케이스 수 T를 읽고, 케이스마다 정렬된 서로 다른 정수 배열을 전역 배열 list에 읽어 배열의 모든 원소를 키로 삼아 강의 코드 방식의 보간 탐색과 이진 탐색의 확인 횟수(보간은 j를 계산해 list[j]를 확인한 횟수, 마지막 list[low] == key 확인은 세지 않음)의 합·평균·최대를 출력한다. 마지막에 총 횟수가 적은 쪽을 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 100

int list[MAX_SIZE];

int interpol_probes(int key, int n)
{
    int low, high, j, probes = 0;
    low = 0;
    high = n - 1;
    while ((list[high] >= key) && (key > list[low])) {
        j = ((float)(key - list[low]) / (list[high] - list[low]) * (high - low)) + low;
        probes++;
        if (key > list[j]) low = j + 1;
        else if (key < list[j]) high = j - 1;
        else low = j;
    }
    return probes;
}

int binary_probes(int key, int n)
{
    int low = 0, high = n - 1, middle, probes = 0;
    while (low <= high) {
        middle = (low + high) / 2;
        probes++;
        if (key == list[middle]) return probes;
        else if (key > list[middle]) low = middle + 1;
        else high = middle - 1;
    }
    return probes;
}

int main(void)
{
    FILE *fp;
    int t, tc, n, i, p;
    int ti, tb, mi, mb, worst;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &t) != 1) {
        fclose(fp);
        return 1;
    }
    for (tc = 1; tc <= t; tc++) {
        if (fscanf(fp, "%d", &n) != 1 || n < 1 || n > MAX_SIZE) break;
        for (i = 0; i < n; i++)
            fscanf(fp, "%d", &list[i]);
        ti = tb = mi = mb = 0;
        worst = list[0];
        for (i = 0; i < n; i++) {
            p = interpol_probes(list[i], n);
            ti += p;
            if (p > mi) {
                mi = p;
                worst = list[i];
            }
            p = binary_probes(list[i], n);
            tb += p;
            if (p > mb) mb = p;
        }
        printf("case %d (n=%d)\n", tc, n);
        printf("  interpolation: total %d, avg %.3f, max %d (worst key %d)\n", ti, (double)ti / n, mi, worst);
        printf("  binary: total %d, avg %.3f, max %d\n", tb, (double)tb / n, mb);
        if (ti < tb) printf("  fewer probes: interpolation\n");
        else if (ti > tb) printf("  fewer probes: binary\n");
        else printf("  fewer probes: tie\n");
    }
    fclose(fp);
    return 0;
}

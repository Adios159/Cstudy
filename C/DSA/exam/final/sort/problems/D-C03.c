/* 이미 오름차순으로 정렬된 두 파일 data1.txt, data2.txt를 읽어 하나의 정렬된 배열로 합친다.
   두 배열의 앞에서부터 비교하며 작은 쪽을 꺼내는 merge 과정만 사용하고, 비교 횟수를 센다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int *read_sorted(const char *name, int *count)
{
    FILE *fp;
    int *a;
    int i;

    fp = fopen(name, "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return NULL;
    }
    if (fscanf(fp, "%d", count) != 1 || *count <= 0) {
        fclose(fp);
        return NULL;
    }
    a = (int *)malloc(sizeof(int) * (*count));
    if (a == NULL) {
        fclose(fp);
        return NULL;
    }
    for (i = 0; i < *count; i++)
        fscanf(fp, "%d", &a[i]);
    fclose(fp);
    return a;
}

int merge_two(int a[], int na, int b[], int nb, int out[], int *rest)
{
    int i = 0, j = 0, k = 0, cmp = 0;

    while (i < na && j < nb) {
        cmp++;
        if (a[i] <= b[j])
            out[k++] = a[i++];
        else
            out[k++] = b[j++];
    }
    *rest = (na - i) + (nb - j);
    while (i < na)
        out[k++] = a[i++];
    while (j < nb)
        out[k++] = b[j++];
    return cmp;
}

int main(void)
{
    int *a, *b, *out;
    int na, nb, i, cmp, rest;

    a = read_sorted("data1.txt", &na);
    if (a == NULL)
        return 1;
    b = read_sorted("data2.txt", &nb);
    if (b == NULL) {
        free(a);
        return 1;
    }
    out = (int *)malloc(sizeof(int) * (na + nb));
    if (out == NULL) {
        free(a);
        free(b);
        return 1;
    }

    cmp = merge_two(a, na, b, nb, out, &rest);
    printf("data1: %d개, data2: %d개\n", na, nb);
    printf("merged:");
    for (i = 0; i < na + nb; i++)
        printf(" %d", out[i]);
    printf("\n");
    printf("비교 횟수: %d\n", cmp);
    printf("비교 없이 복사한 원소 수: %d\n", rest);

    free(a);
    free(b);
    free(out);
    return 0;
}

/*
 * data.txt에서 "이름 점수" 형식의 학생 레코드를 파일 끝까지 읽어 구조체 element에 저장하고,
 * 점수를 키로 하는 최대 히프로 히프 정렬한 뒤 점수가 높은 순서대로 순위표를 출력한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    char name[20];
    int score;
} element;

typedef struct {
    element heap[MAX_SIZE];
    int heap_size;
} HeapType;

void init(HeapType *h)
{
    h->heap_size = 0;
}

void insert_max_heap(HeapType *h, element item)
{
    int i;
    i = ++(h->heap_size);
    while ((i != 1) && (item.score > h->heap[i / 2].score)) {
        h->heap[i] = h->heap[i / 2];
        i /= 2;
    }
    h->heap[i] = item;
}

element delete_max_heap(HeapType *h)
{
    int parent, child;
    element item, temp;
    item = h->heap[1];
    temp = h->heap[(h->heap_size)--];
    parent = 1;
    child = 2;
    while (child <= h->heap_size) {
        if ((child < h->heap_size) && (h->heap[child].score < h->heap[child + 1].score))
            child++;
        if (temp.score >= h->heap[child].score) break;
        h->heap[parent] = h->heap[child];
        parent = child;
        child *= 2;
    }
    h->heap[parent] = temp;
    return item;
}

void heap_sort(element a[], int n)
{
    int i;
    HeapType *h;
    h = (HeapType *)malloc(sizeof(HeapType));
    if (h == NULL) return;
    init(h);
    for (i = 0; i < n; i++)
        insert_max_heap(h, a[i]);
    for (i = n - 1; i >= 0; i--)
        a[i] = delete_max_heap(h);
    free(h);
}

int main(void)
{
    FILE *fp;
    element list[MAX_SIZE];
    int n = 0, i;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (n < MAX_SIZE && fscanf(fp, "%19s %d", list[n].name, &list[n].score) == 2)
        n++;
    fclose(fp);

    heap_sort(list, n);
    printf("순위 이름 점수\n");
    for (i = n - 1; i >= 0; i--)
        printf("%4d %s %d\n", n - i, list[i].name, list[i].score);
    return 0;
}

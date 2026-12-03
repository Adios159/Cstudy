/*
 * data.txt에서 n과 n개의 정수를 읽어 최대 히프에 차례로 삽입한 뒤
 * 히프 구성 직후의 배열을 출력하고, 삭제를 반복하여 오름차순으로 정렬한 결과를 출력한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int key;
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
    while ((i != 1) && (item.key > h->heap[i / 2].key)) {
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
        if ((child < h->heap_size) && (h->heap[child].key < h->heap[child + 1].key))
            child++;
        if (temp.key >= h->heap[child].key) break;
        h->heap[parent] = h->heap[child];
        parent = child;
        child *= 2;
    }
    h->heap[parent] = temp;
    return item;
}

void print_array(element a[], int from, int to)
{
    int i;
    for (i = from; i <= to; i++) {
        if (i > from) printf(" ");
        printf("%d", a[i].key);
    }
    printf("\n");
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
    printf("heap: ");
    print_array(h->heap, 1, h->heap_size);
    for (i = n - 1; i >= 0; i--)
        a[i] = delete_max_heap(h);
    free(h);
}

int main(void)
{
    FILE *fp;
    element list[MAX_SIZE];
    int n, i;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d", &n);
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &list[i].key);
    fclose(fp);

    heap_sort(list, n);
    printf("sorted: ");
    print_array(list, 0, n - 1);
    return 0;
}

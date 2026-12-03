/*
 * data.txt의 정수들을 최대 히프에 넣은 뒤, 최댓값을 하나씩 삭제하면서
 * 삭제된 값과 삭제 직후의 히프 배열 상태를 매번 출력한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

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

void print_heap(HeapType *h)
{
    int i;
    if (h->heap_size == 0) {
        printf("(empty)");
        return;
    }
    for (i = 1; i <= h->heap_size; i++) {
        if (i > 1) printf(" ");
        printf("%d", h->heap[i].key);
    }
}

int main(void)
{
    FILE *fp;
    HeapType h;
    element e;
    int cnt = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    init(&h);
    while (fscanf(fp, "%d", &e.key) == 1) {
        insert_max_heap(&h, e);
        cnt++;
    }
    fclose(fp);

    printf("build: ");
    print_heap(&h);
    printf("\n");
    while (h.heap_size > 0) {
        e = delete_max_heap(&h);
        printf("delete %d -> ", e.key);
        print_heap(&h);
        printf("\n");
    }
    printf("총 %d개 삭제\n", cnt);
    return 0;
}

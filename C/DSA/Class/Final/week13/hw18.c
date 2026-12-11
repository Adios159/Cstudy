// data1.txt에서 정수 데이터를 읽어 기수 정렬(Radix Sort)로 오름차순 정렬하는 프로그램이다.
// 연결 리스트 기반 큐 10개(버킷)를 사용해 낮은 자릿수부터 3자리까지 분배·수집을 반복한다.
// 정렬 전과 정렬 후의 데이터를 출력한다.
#include <stdio.h>
#include <stdlib.h>

#define BUCKETS 10
#define DIGITS 3
#define MAX_DATA 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *front, *rear;
} Queue;

void init(Queue *q) { q->front = q->rear = NULL; }

void enqueue(Queue *q, int data) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->data = data;
    n->next = NULL;
    if (q->rear) q->rear->next = n;
    else q->front = n;
    q->rear = n;
}

int dequeue(Queue *q) {
    Node *n = q->front;
    int d = n->data;
    q->front = n->next;
    if (!q->front) q->rear = NULL;
    free(n);
    return d;
}

int is_empty(Queue *q) { return q->front == NULL; }

void print_list(int list[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d", list[i]);
        if (i < n - 1) printf(" > ");
    }
    printf(" >\n");
}

void radix_sort(int list[], int n) {
    Queue queues[BUCKETS];
    int factor = 1;

    printf("< 정렬 과정 >\n");
    for (int d = 0; d < DIGITS; d++) {
        for (int b = 0; b < BUCKETS; b++) init(&queues[b]);

        for (int i = 0; i < n; i++)
            enqueue(&queues[(list[i] / factor) % 10], list[i]);

        printf("-Digit %d-\n", d + 1);
        for (int b = 0; b < BUCKETS; b++) {
            printf("Bucket[%d] :", b);
            if (is_empty(&queues[b])) {
                printf(" Empty\n");
                continue;
            }
            for (Node *p = queues[b].front; p; p = p->next)
                printf(" %d", p->data);
            printf("\n");
        }
        printf("\n");

        int k = 0;
        for (int b = 0; b < BUCKETS; b++)
            while (!is_empty(&queues[b]))
                list[k++] = dequeue(&queues[b]);

        factor *= 10;
    }
}

int main(void) {
    int list[MAX_DATA] = {0};
    int n = 0;

    FILE *fp = fopen("data1.txt", "r");
    if (fp == NULL) {
        printf("data1.txt 파일을 열 수 없습니다.\n");
        exit(1);
    }
    while (n < MAX_DATA && fscanf(fp, "%d", &list[n]) == 1)
        n++;
    fclose(fp);

    printf("< 정렬전 데이터 >\n");
    print_list(list, n);
    printf("\n");

    radix_sort(list, n);

    printf("< 정렬후 데이터 >\n");
    print_list(list, n);
    return 0;
}

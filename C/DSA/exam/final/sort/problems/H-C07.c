/*
 * data.txt에서 n과 n개의 두 자리 정수를 읽어 큐 10개를 버킷으로 사용하는 LSD 기수 정렬을 수행한다.
 * 일의 자리, 십의 자리 처리가 끝날 때마다 배열 상태를 출력한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define DIGITS 2

#define MAX_QUEUE_SIZE 100
#define BUCKETS 10

typedef struct {
    int data[MAX_QUEUE_SIZE];
    int front, rear;
} QueueType;

void queue_init(QueueType *q)
{
    q->front = q->rear = 0;
}

int is_empty(QueueType *q)
{
    return q->front == q->rear;
}

int is_full(QueueType *q)
{
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

void enqueue(QueueType *q, int item)
{
    if (is_full(q)) {
        printf("큐가 포화상태입니다\n");
        exit(1);
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->data[q->rear] = item;
}

int dequeue(QueueType *q)
{
    if (is_empty(q)) {
        printf("큐가 공백상태입니다\n");
        exit(1);
    }
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return q->data[q->front];
}

void print_list(int list[], int n)
{
    int i;
    for (i = 0; i < n; i++) {
        if (i > 0) printf(" ");
        printf("%d", list[i]);
    }
    printf("\n");
}

void radix_sort(int list[], int n)
{
    int i, b, d, factor = 1;
    QueueType queues[BUCKETS];
    for (b = 0; b < BUCKETS; b++) queue_init(&queues[b]);
    for (d = 0; d < DIGITS; d++) {
        for (i = 0; i < n; i++)
            enqueue(&queues[(list[i] / factor) % 10], list[i]);
        for (b = i = 0; b < BUCKETS; b++)
            while (!is_empty(&queues[b]))
                list[i++] = dequeue(&queues[b]);
        factor *= 10;
        printf("digit %d: ", d + 1);
        print_list(list, n);
    }
}

int main(void)
{
    FILE *fp;
    int list[MAX_QUEUE_SIZE];
    int n, i;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    fscanf(fp, "%d", &n);
    for (i = 0; i < n; i++)
        fscanf(fp, "%d", &list[i]);
    fclose(fp);

    radix_sort(list, n);
    return 0;
}

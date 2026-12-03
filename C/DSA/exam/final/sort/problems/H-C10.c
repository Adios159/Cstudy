/*
 * data.txt에 파일 끝까지 저장된 정수(음수 포함)를 기수 정렬한다.
 * 음수는 절댓값으로 기수 정렬한 뒤 역순으로 뒤집고, 0 이상의 수는 그대로 정렬하여
 * 음수 부분 뒤에 이어 붙인다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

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

void radix_sort(int list[], int n)
{
    int i, b, max, factor;
    QueueType queues[BUCKETS];
    if (n == 0) return;
    max = list[0];
    for (i = 1; i < n; i++)
        if (list[i] > max) max = list[i];
    for (b = 0; b < BUCKETS; b++) queue_init(&queues[b]);
    for (factor = 1; max / factor > 0; factor *= 10) {
        for (i = 0; i < n; i++)
            enqueue(&queues[(list[i] / factor) % 10], list[i]);
        for (b = i = 0; b < BUCKETS; b++)
            while (!is_empty(&queues[b]))
                list[i++] = dequeue(&queues[b]);
    }
}

void print_list(const char *label, int list[], int n)
{
    int i;
    printf("%s:", label);
    for (i = 0; i < n; i++)
        printf(" %d", list[i]);
    printf("\n");
}

int main(void)
{
    FILE *fp;
    int neg[MAX_QUEUE_SIZE - 1], pos[MAX_QUEUE_SIZE - 1], res[2 * (MAX_QUEUE_SIZE - 1)];
    int nn = 0, np = 0, x, i, r = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (fscanf(fp, "%d", &x) == 1) {
        if (x < 0 && nn < MAX_QUEUE_SIZE - 1) neg[nn++] = -x;
        else if (x >= 0 && np < MAX_QUEUE_SIZE - 1) pos[np++] = x;
    }
    fclose(fp);

    radix_sort(neg, nn);
    radix_sort(pos, np);
    print_list("음수(절댓값 정렬)", neg, nn);
    print_list("0 이상", pos, np);
    for (i = nn - 1; i >= 0; i--)
        res[r++] = -neg[i];
    for (i = 0; i < np; i++)
        res[r++] = pos[i];
    print_list("결과", res, r);
    return 0;
}

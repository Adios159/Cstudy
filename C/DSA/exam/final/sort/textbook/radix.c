#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE 100
#define BUCKETS 10  // 버킷 개수 (10진수: 0~9)
#define DIGITS 4    // 처리할 최대 자릿수

/* ========== 원형 큐 ========== */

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
        fprintf(stderr, "큐가 포화상태입니다\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->data[q->rear] = item;
}

int dequeue(QueueType *q)
{
    if (is_empty(q)) {
        fprintf(stderr, "큐가 공백상태입니다\n");
        exit(1);
    }
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return q->data[q->front];
}

/* ========== 기수 정렬 ========== */

// 낮은 자릿수부터 차례로 정렬 (LSD, 0 이상의 정수만 가능)
void radix_sort(int list[], int n)
{
    QueueType queues[BUCKETS];
    int factor = 1;  // 현재 자릿수 (1, 10, 100, ...)

    for (int b = 0; b < BUCKETS; b++)
        queue_init(&queues[b]);

    for (int d = 0; d < DIGITS; d++) {
        // 분배: 현재 자릿수 값에 해당하는 버킷에 삽입
        for (int i = 0; i < n; i++) {
            int digit = (list[i] / factor) % BUCKETS;
            enqueue(&queues[digit], list[i]);
        }

        // 수집: 0번 버킷부터 순서대로 꺼내 배열에 저장
        int i = 0;
        for (int b = 0; b < BUCKETS; b++) {
            while (!is_empty(&queues[b]))
                list[i++] = dequeue(&queues[b]);
        }

        factor *= BUCKETS;
    }
}

/* ========== 출력 및 실행 ========== */

void print_list(int list[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", list[i]);
    printf("\n");
}

int main(void)
{
    int a[] = { 28, 93, 39, 81, 62, 72, 38, 26 };
    int n = sizeof(a) / sizeof(a[0]);

    printf("정렬 전: ");
    print_list(a, n);

    radix_sort(a, n);

    printf("정렬 후: ");
    print_list(a, n);

    return 0;
}

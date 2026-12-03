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

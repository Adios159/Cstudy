/* data.txt의 각 줄 "이름 학번 점수"를 파일 끝까지 읽어 구조체 배열에 저장하고,
   퀵 정렬로 점수 내림차순, 점수가 같으면 학번 오름차순으로 정렬해 순위와 함께 출력한다.
   순서 비교는 precedes 함수 하나에 모아 partition이 이 함수만 호출하도록 한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_SIZE 50

typedef struct {
    char name[20];
    int id;
    int score;
} Student;

int precedes(Student a, Student b)
{
    if (a.score != b.score)
        return a.score > b.score;
    return a.id < b.id;
}

int partition(Student list[], int left, int right)
{
    Student pivot, temp;
    int low, high;

    low = left;
    high = right + 1;
    pivot = list[left];
    do {
        do
            low++;
        while (low <= right && precedes(list[low], pivot));
        do
            high--;
        while (precedes(pivot, list[high]));
        if (low < high) {
            temp = list[low];
            list[low] = list[high];
            list[high] = temp;
        }
    } while (low < high);
    temp = list[left];
    list[left] = list[high];
    list[high] = temp;
    return high;
}

void quick_sort(Student list[], int left, int right)
{
    if (left < right) {
        int q = partition(list, left, right);
        quick_sort(list, left, q - 1);
        quick_sort(list, q + 1, right);
    }
}

int main(void)
{
    FILE *fp;
    Student list[MAX_SIZE];
    int n = 0, i;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (n < MAX_SIZE && fscanf(fp, "%19s %d %d", list[n].name, &list[n].id, &list[n].score) == 3)
        n++;
    fclose(fp);

    quick_sort(list, 0, n - 1);
    for (i = 0; i < n; i++)
        printf("%2d위 %-7s %d %3d\n", i + 1, list[i].name, list[i].id, list[i].score);
    return 0;
}

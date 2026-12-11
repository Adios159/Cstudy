// data3.txt에서 학생 정보(이름, 학번, 전화번호)를 읽어 셸 정렬(Shell Sort)로 정렬하는 프로그램이다.
// gap을 n/2부터 절반씩 줄이며(짝수면 +1) 각 gap 간격 부분 리스트에 삽입 정렬을 적용해 학번 내림차순으로 정렬한다.
// 정렬 전과 정렬 후의 학생 목록을 출력한다.
#include <stdio.h>
#include <stdlib.h>

#define MAX_STUDENT 100

typedef struct {
    char name[20];
    int id;
    char phone[20];
} Student;

void print_students(Student arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%s %d %s\n", arr[i].name, arr[i].id, arr[i].phone);
}

// gap 간격 삽입 정렬 (학번 내림차순)
void gap_insertion_sort(Student arr[], int first, int last, int gap) {
    for (int i = first + gap; i <= last; i += gap) {
        Student key = arr[i];
        int j;
        for (j = i - gap; j >= first && arr[j].id < key.id; j -= gap)
            arr[j + gap] = arr[j];
        arr[j + gap] = key;
    }
}

void shell_sort(Student arr[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        if (gap % 2 == 0) gap++;
        for (int i = 0; i < gap; i++)
            gap_insertion_sort(arr, i, n - 1, gap);
    }
}

int main(void) {
    Student list[MAX_STUDENT];
    int n = 0;

    FILE *fp = fopen("data3.txt", "r");
    if (fp == NULL) {
        printf("data3.txt 파일을 열 수 없습니다.\n");
        exit(1);
    }
    while (n < MAX_STUDENT &&
           fscanf(fp, "%19s %d %19s", list[n].name, &list[n].id, list[n].phone) == 3)
        n++;
    fclose(fp);

    printf("<정렬 전>\n");
    print_students(list, n);

    shell_sort(list, n);

    printf("\n<정렬 후>\n");
    print_students(list, n);
    return 0;
}

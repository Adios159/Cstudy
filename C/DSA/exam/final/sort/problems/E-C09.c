/* 학생 레코드(이름, 점수)를 선택 정렬(오름차순)하고, 같은 점수끼리
   입력 순서가 바뀐 이웃 쌍을 모두 찾아 선택 정렬의 불안정성을 보인다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50

typedef struct {
    char name[20];
    int score;
    int order;
} Student;

void selection_sort(Student s[], int n)
{
    int i, j, least;
    Student temp;
    for (i = 0; i < n - 1; i++) {
        least = i;
        for (j = i + 1; j < n; j++)
            if (s[j].score < s[least].score) least = j;
        temp = s[i];
        s[i] = s[least];
        s[least] = temp;
    }
}

int main(void)
{
    FILE *fp;
    Student s[MAX_SIZE];
    int n, i, bad = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1 || n > MAX_SIZE) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++) {
        fscanf(fp, "%19s %d", s[i].name, &s[i].score);
        s[i].order = i + 1;
    }
    fclose(fp);

    selection_sort(s, n);
    for (i = 0; i < n; i++)
        printf("%s(%d) #%d\n", s[i].name, s[i].score, s[i].order);
    for (i = 0; i < n - 1; i++)
        if (s[i].score == s[i + 1].score && s[i].order > s[i + 1].order) {
            printf("순서 뒤바뀜: %s(#%d) -> %s(#%d)\n", s[i].name, s[i].order, s[i + 1].name, s[i + 1].order);
            bad++;
        }
    printf("뒤바뀐 이웃 쌍: %d개\n", bad);
    return 0;
}

/* data.txt에서 이름순(strcmp 기준 오름차순)으로 정렬된 학생 레코드를 읽고, 파일 끝까지 읽은 이름마다 정렬 배열용 순차 탐색(키보다 큰 이름을 만나면 중단)을 하여 학번·점수와 비교 횟수를 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX_SIZE 50

typedef struct {
    char name[20];
    int id;
    int score;
} Student;

int search_sorted(Student list[], int n, const char *name, int *cmp)
{
    int i, c;
    *cmp = 0;
    for (i = 0; i < n; i++) {
        (*cmp)++;
        c = strcmp(list[i].name, name);
        if (c == 0) return i;
        if (c > 0) return -1;
    }
    return -1;
}

int main(void)
{
    FILE *fp;
    Student list[MAX_SIZE];
    char name[20];
    int n, i, idx, cmp;
    int saved = 0;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1 || n > MAX_SIZE) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
        fscanf(fp, "%19s %d %d", list[i].name, &list[i].id, &list[i].score);

    while (fscanf(fp, "%19s", name) == 1) {
        idx = search_sorted(list, n, name, &cmp);
        if (idx >= 0) {
            printf("%s: id %d, score %d (%d compares)\n", name, list[idx].id, list[idx].score, cmp);
        } else {
            printf("%s: not found (%d compares)\n", name, cmp);
            saved += n - cmp;
        }
    }
    fclose(fp);

    printf("compares saved by early stop: %d\n", saved);
    return 0;
}

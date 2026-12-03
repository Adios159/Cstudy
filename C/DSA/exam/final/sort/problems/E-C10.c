/* data.txt의 영문 이름 n개를 문자열 배열에 읽어 삽입 정렬(사전순)하면서
   패스마다 배열을 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50
#define NAME_LEN 20

void print_names(char names[][NAME_LEN], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%s ", names[i]);
    printf("\n");
}

// 문자열 2차원 배열(names)을 사전순(오름차순)으로 삽입 정렬하는 함수
void insertion_sort_str(char names[][NAME_LEN], int n)
{
    int i, j;
    char key[NAME_LEN]; // 현재 삽입할 대상 문자열을 임시로 보관할 버퍼

    // 첫 번째 원소(인덱스 0)는 이미 정렬된 상태로 간주하고, 두 번째 원소(인덱스 1)부터 순회
    for (i = 1; i < n; i++) {
        // 1. 현재 정렬 대상이 되는 문자열을 key에 복사해 둠
        strcpy(key, names[i]);

        // 2. 정렬된 앞부분(i-1부터 0까지)을 역순으로 탐색하며 key가 들어갈 위치 찾기
        //    names[j]가 key보다 사전순으로 뒤에 있다면(strcmp > 0), 한 칸씩 뒤로 밀어냄
        for (j = i - 1; j >= 0 && strcmp(names[j], key) > 0; j--)
            strcpy(names[j + 1], names[j]);

        // 3. 밀어내기가 끝난 빈자리(j + 1)에 보관해 둔 key 문자열을 최종 삽입
        strcpy(names[j + 1], key);

        // 현재 회차(pass)의 정렬 결과를 출력
        printf("pass %d: ", i);
        print_names(names, n);
    }
}

int main(void)
{
    FILE *fp;
    char names[MAX_SIZE][NAME_LEN];
    int n, i;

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
        fscanf(fp, "%19s", names[i]);
    fclose(fp);

    insertion_sort_str(names, n);
    return 0;
}

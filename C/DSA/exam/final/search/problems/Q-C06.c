/* data.txt에서 영단어와 뜻이 사전순(strcmp 기준)으로 저장된 영한 사전을 읽고, 파일 끝까지 읽은 단어마다 strcmp를 이용한 이진 탐색으로 뜻을 찾아 mid를 확인한 횟수와 함께 출력한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char word[24];
    char meaning[32];
} Entry;

int search_word(Entry dict[], int n, const char *word, int *probes)
{
    int low = 0, high = n - 1, middle, c;
    *probes = 0;
    while (low <= high) {
        middle = (low + high) / 2;
        (*probes)++;
        c = strcmp(word, dict[middle].word);
        if (c == 0) return middle;
        else if (c > 0) low = middle + 1;
        else high = middle - 1;
    }
    return -1;
}

int main(void)
{
    FILE *fp;
    Entry dict[MAX_SIZE];
    char word[24];
    int n, i, idx, probes;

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
        fscanf(fp, "%23s %31s", dict[i].word, dict[i].meaning);

    while (fscanf(fp, "%23s", word) == 1) {
        idx = search_word(dict, n, word, &probes);
        if (idx >= 0)
            printf("%s: %s (%d probes)\n", word, dict[idx].meaning, probes);
        else
            printf("%s: not found (%d probes)\n", word, probes);
    }
    fclose(fp);
    return 0;
}

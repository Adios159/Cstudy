// data.txt의 정수 데이터에서 사용자가 입력한 값을 탐색하고 탐색 시간을 비교하는 프로그램이다.
// 순차 탐색, 보초법을 쓴 개선된 순차 탐색, 이진 탐색 함수를 구현하고 clock()으로 시간을 측정한다.
// 탐색 성공/실패 여부와 각 탐색 방법의 소요 시간을 출력한다. (작성 중인 미완성 코드)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define CRT_SECURE_NO_WARNINGES

int seq_search(int key, int low, int high, int list[]) {
    for(int i = low; i <= high; i++) {
        if(list[i] == key) {
            return i;
        }
    }
    return -1;
}

int better_seq_search(int key, int low, int high, int list[]) {
    list[high + 1] = key;
    int i = low;
    while(list[i] != key) {
        i++;
    }

    if(i == (high + 1)) {
        return -1;
    }
    return i;
}

int binary_search(int key, int low, int high, int list[]) {
    int mid;

    while(low <= high) {
        mid = (low + high) / 2;
        if(key == list[mid]) {
            return mid;
        }
        else if(key > list[mid]) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return -1;
}


int main(void) {
    FILE *fp = fopen("data.txt", "r");
    if(fp == NULL) {
        exit(1);
    }

    int cnt = 0, temp, i, key;
    clock_t start1, end1, start2, end2, start3, end3;
    while(!feof(fp)) {
        fscanf(fp, "%d", &temp);
        cnt++;
    }
    rewind(fp);

    int *list = (int*)malloc(sizeof(int) * (cnt * 2));
    if(list == NULL) {
        exit(2);
    }
    
    printf("데이터 개수: %d", cnt);
    printf("찾고싶은 데이터: ");
    scanf("%d", &key);

    start1 = clock();
    int flag1 = seq_search(key, 0, cnt - 1, list);
    end1 = clock;
    double result1 = (end1 - start1) / CLOCKS_PER_SEC;

    start2 = clock();
    int flag2 = seq_search(key, 0, cnt - 1, list);
    end2 = clock;
    double result2 = (end2 - start2) / CLOCKS_PER_SEC;

    start3 = clock();
    int flag3 = seq_search(key, 0, cnt - 1, list);
    end3 = clock;
    double result3 = (end3 - start3) / CLOCKS_PER_SEC;

    if(flag1 == -1 || flag2 == -1) {
        printf("<탐색 실패>");
    }

    else {
        printf("<탐색 성공>");
        printf("순차 탐색 시간: %.5f", result1);
        printf("개선된 순차 탐색 시간: %.5f", result2);
    }

    free(list);
    free(fp);
    return 0;
}

// 1. 다익스트라 알고리즘(실습에는 안냈던 형식의 데이터셋을 줄 것, 디스턴스배열과 비지티드 배열 선택한 간선의 비중을 출력하는 문제)
// 2. AVL트리 (수업 문제와 거의 유사할 예정. 실습 시간 때 잘 해놨으면 AVL트리 코드는 복붙만 하면 됨. 데이터셋에 맞게 변형만 하고 요구사항에 맞춰 main만 잘 쓰면 되는 문)
// 3. 정렬 코드와 탐색 코드 잘 준비해 둘 것
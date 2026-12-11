#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _CRT_SECURE_NO_WARNINGS
#define SWAP(x, y, t) ((t) = (x), (x) = (y), (y) = (t))

typedef struct {
    char name[20];
    int id;
    int score;
} Student;

void print_students(Student* arr, int n) {
    printf("---------------------\n");
    printf("| 이름 | 학 번 |총점|\n");
    printf("---------------------\n");
    for (int i = 0; i < n; i++) {
        printf("|%s| %d| %d |\n", arr[i].name, arr[i].id, arr[i].score);
    }
    printf("---------------------\n\n");
}

void insertion_sort_name(Student* arr, int n) {
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;
        while (j >= 0 && strcmp(arr[j].name, key.name)) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int partition(Student* list, int left, int right) {
    int pivot, temp;
    int low, high;

    low = left;
    high = right + 1;
    pivot = list[left].id;
    printf("\n-Pivot : %d-\n", pivot);
    do {
        do low++;
        while (low <= right && list[low].id < pivot);
        do high--;
        while (high >= left && list[high].id > pivot);

        if (low < high) {
            SWAP(list[low].id, list[high].id, temp);
        }
    } while (low < high);
    SWAP(list[left].id, list[high].id, temp);
    return high;
}

void quick_sort_id(Student list[], int left, int right) {
    if (left < right) {
        int q = partition(list, left, right);
        quick_sort_id(list, left, q - 1);
        quick_sort_id(list, q + 1, right);
    }
}

void selection_sort_score(Student* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].score < arr[min_idx].score) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            Student temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }
}

int main() {
    FILE* fp = fopen("data03.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    int count = 0;
    char temp_name[20];
    char cmd;
    int temp_id, temp_score;
    while (fscanf(fp, "%s %s %d %d",&cmd, temp_name, &temp_id, &temp_score) == 4) {
        count++;
    }

    Student* origin = (Student*)malloc(sizeof(Student) * count);
    Student* list = (Student*)malloc(sizeof(Student) * count);

    rewind(fp);
    for (int i = 0; i < count; i++) {
        fscanf(fp, "%s %d %s %d", &cmd, &temp_id, temp_name, &temp_score);
        origin[i].id = temp_id;
        strcpy(temp_name, origin[i].name);
        origin[i].score = temp_score;
        printf("%d %s %d 삽입완료\n", temp_id, temp_name, temp_score);
    }
    fclose(fp);

    char want[10];
    int times;
    while(fscanf(fp, "%c %s %d", &cmd, want, &times) == 3) {
        if(want == "name") {
            memcpy(list, origin, sizeof(Student) * count);
            insertion_sort_name(list, count);
            print_students(list, times);
        }
        if(want == "id") {
            memcpy(list, origin, sizeof(Student) * count);
            quick_sort_id(list, 0, count);
            print_students(list, times);
        }
        else {
            memcpy(list, origin, sizeof(Student) * count);
            selection_sort_score(list, count);
            print_students(list, times);
        }
    }


    free(origin);
    free(list);

    return 0;
}
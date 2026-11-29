#include <stdlib.h>
#include <stdio.h>

#define BUCKETS 10
#define DIGITS 3
#define MAX_DATA 100

void radix_sort(int list[], int n) {

}

int main() {
    int list[MAX_DATA] = {0};
    int n = 0;
    
    FILE *fp = fopen("data.txt", "r");
    if(fp == NULL) {
        exit(1);
    }

    while(!feof(fp)) {
        n++;
    }
}
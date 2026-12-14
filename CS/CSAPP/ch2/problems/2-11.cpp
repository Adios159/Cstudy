#include <iostream>
using namespace std;

void inplace_swap(int *a, int *b) {
    *b = *a ^ *b;
    *a = *a ^ *b;
    *b = *a ^ *b;
}

void reverse_array(int arr[], int cnt) {
    int first, last;
    for(first = 0, last = cnt - 1; first <= last; first++, last--) {\
        if(first == last) {
            break;
        }
        inplace_swap(&arr[first], &arr[last]);
    }
}

int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    for(int i = 0; i < 5; i++) {
        cout << arr[i] << ' ';
    }
    cout << "\n";
    
    reverse_array(arr, 5);
    for(int i = 0; i < 5; i++) {
        cout << arr[i] << ' ';
    }
    cout << "\n";
    return 0;
}
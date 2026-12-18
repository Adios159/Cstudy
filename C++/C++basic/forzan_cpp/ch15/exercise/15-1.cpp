#include <iostream>
using namespace std;

template<typename T>
T minimum(T arr[], int length) {
    T min = arr[0];
    for(int i = 1; i < length; i++) {
        if(min > arr[i])
            min = arr[i];
    }

    return min;
}

int main() {
    int arr[7] = {3, 8, 1, 14, 3, 10, 20};
    cout << minimum(arr, 7) << endl;
    return 0;
}
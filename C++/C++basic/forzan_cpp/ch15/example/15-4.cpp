#include <iostream>
using namespace std;

template<typename T, int n>
void print(T(&array)[n]) {
    for(int i = 0; i < n; i++) {
        cout << array[i] << ' ';
    }
    cout << endl;
}

int main() {
    int arr1[5] = {1, 2, 3, 4, 5};
    char arr2[5] = {'H', 'e', 'l', 'l', 'o'};

    print(arr1);
    print(arr2);

    return 0;
}
#include <iostream>
using namespace std;

void inplace_swap(int *a, int *b) {
    *b = *a ^ *b;
    cout << *a << ' ' << *b << endl;
    *a = *a ^ *b;
    cout << *a << ' ' << *b << endl;
    *b = *a ^ *b;
    cout << *a << ' ' << *b << endl;
}

int main() {
    int a = 10, b = 20;
    cout << a << ' ' << b << endl;
    inplace_swap(&a, &b);

    return 0;
}
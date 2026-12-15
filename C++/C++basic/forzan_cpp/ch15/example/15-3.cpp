#include <iostream>
using namespace std;

template<typename T>
T swap_two(T& a, T& b) {
    T swap = a;
    a = b;
    b = a;
}

int main() {
    int a = 1, b = 2;
    float c = 1.0, d = 2.0;
    char e = 'A', f = 'B';
    cout << swap_two(a, b) << endl << swap_two(c, d) << endl << swap_two(e, f) << endl;
}
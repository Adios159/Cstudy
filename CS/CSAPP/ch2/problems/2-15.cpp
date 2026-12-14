#include <iostream>
using namespace std;

int my_compare(int a, int b) {
    return!(a ^ b);
}

int main() {
    int a = 30, b = 5;
    int c = 7, d = 7;

    cout << a << ' ' << b << ' ' << my_compare(a, b) << endl;
    cout << c << ' ' << d << ' ' << my_compare(c, d) << endl;

    return 0;
}
#include <iostream>
using namespace std;

int bool_or(int x, int y) {
    int result = x | y;
    return result;
}

int bool_xor(int x, int y) {
    int result = x ^ y;
    return result;
}

int main() {
    int x = 3, y = 5;
    cout << x << ' ' << y << endl << bool_or(x, y) << ' ' << bool_xor(x, y) << endl;

    return 0;
}
#include <iostream>
using namespace std;

int reverse_sign(int a) {
    if(a == -8) {
        return a;
    }
    return a * -1;
}

int main() {
    int a = 2, b = 3, c = 9, d = 0xB, e = 0xC;
    cout << reverse_sign(a) << ' ' << reverse_sign(b) << ' ' << reverse_sign(c) << ' ';
    cout << reverse_sign(d) << ' ' << reverse_sign(e) << ' ' << endl;
    return 0;
}
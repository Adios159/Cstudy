#include <bitset>
#include <iostream>
using namespace std;

void print_result(int x, unsigned int x1) {
    cout << uppercase << x << ' ' <<  uppercase << (x << 2) << ' ' << uppercase << (x >> 3) << ' ' << uppercase << (x1 >> 3) << endl;
}

int main() {
    int a = 0xD4, b = 0x64, c = 0x72, d = 0x44;
    unsigned int a1 = 0xD4, b1 = 0x64, c1 = 0x72, d1 = 0x44;

    print_result(a, a1);
    print_result(b, b1);
    print_result(c, c1);
    print_result(d, d1);

    return 0;
}
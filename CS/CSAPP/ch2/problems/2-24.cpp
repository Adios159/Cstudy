#include <cstdio>
using namespace std;

unsigned int cut_bit1(int a) {
    return (unsigned int)((a << 29)) >> 29;
}

int cut_bit2(int a) {
    return (int)((a << 29)) >> 29;
}

int main() {
    unsigned int a = 1, b = 3;
    unsigned int c = 5, d = 12, e = 14;
    int a1 = 1, b1 = 3, c1 = 5;
    int d1 = -4, e1 = -2;

    printf("%u %d %u %d\n", a, a1, cut_bit1(a), cut_bit2(a1));
    printf("%u %d %u %d\n", b, b1, cut_bit1(b), cut_bit2(b1));
    printf("%u %d %u %d\n", c, c1, cut_bit1(c), cut_bit2(c1));
    printf("%u %d %u %d\n", d, d1, cut_bit1(d), cut_bit2(d1));
    printf("%u %d %u %d\n", e, e1, cut_bit1(e), cut_bit2(e1));

    return 0;

    
}
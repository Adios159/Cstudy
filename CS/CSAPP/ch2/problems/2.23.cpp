#include <cstdio>
using namespace std;

int fun1(unsigned word) {
    return (int)((word << 24) >> 24);
}

int fun2(unsigned word) {
    return ((int)word << 24) >> 24;
}

int main() {
    unsigned a = 0x00000076, b = 0x87654321;
    unsigned c = 0x000000C9, d = 0xEDCBA987;

    printf("%x %x %x\n", a, fun1(a), fun2(a));
    printf("%x %x %x\n", b, fun1(b), fun2(b));
    printf("%x %x %x\n", c, fun1(c), fun2(c));
    printf("%x %x %x\n", d, fun1(d), fun2(d));

    return 0;
}
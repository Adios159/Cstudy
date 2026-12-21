#include <iostream>
using namespace std;

void uadd_ok(unsigned int a, unsigned int b) {       // 4비트 정수 기준
    cout << ((a + b > 15) ? "No\n" : "Yes\n");
}

int main() {
    unsigned a = 1, b = 3, c = 5, d = 11;
    uadd_ok(a, b);
    uadd_ok(c, d);

    return 0;
}
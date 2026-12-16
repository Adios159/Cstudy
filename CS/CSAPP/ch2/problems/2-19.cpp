#include <stdint.h>
#include <iostream>
using namespace std;

// 클램핑 버전 (C 언어)


// 단순 비트 재해석 (예: -1 -> 4294967295)
uint32_t T2U_Raw(int32_t val) {
    return (uint32_t)val;
}

int main() {
    int a = -1, b = -5, c = 1, d = 8;
    cout << T2U_Raw(a) << T2U_Raw(b) << T2U_Raw(c) << T2U_Raw(d);
    return 0;
}
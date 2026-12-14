#include <iostream>
using namespace std;

long long mask = 0x000000FF;

long long sol1(long long x) {
    return x & mask;
}

long long sol2(long long x) {
    return x ^ ~(mask);
}

long long sol3(long long x) {
    return x | mask;
}

int main() {
    long long x = 0x87654321;
    cout << x << "\n" << mask << endl;
    cout << sol1(x) << endl << sol2(x) << endl << sol3(x) << endl;

    return 0;
}
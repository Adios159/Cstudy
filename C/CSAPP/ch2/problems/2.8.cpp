#include <iostream>
#include <bitset>

using namespace std;

int main(void) {
    int a = 0b01001110;
    int b = 0b11100001;

    cout << "and: " << bitset<8>(a & b) << '\n';
    cout << "or: " << bitset<8>(a | b) << '\n';
    cout << "xor: " << bitset<8>(a ^ b) << '\n';
    cout << "not a: " << bitset<8>(~a) << '\n';
    cout << "not b: " << bitset<8>(~b) << '\n';

    return 0;
}
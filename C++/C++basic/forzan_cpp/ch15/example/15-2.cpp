#include <iostream>
using namespace std;

template<typename T>
T smaller(T a, T b) {
    return (a < b) ? a : b;
}

int main() {
    cout << smaller(1, 2) << endl << smaller(1.0, 1.5) << endl << smaller('A', 'b') << endl;
}
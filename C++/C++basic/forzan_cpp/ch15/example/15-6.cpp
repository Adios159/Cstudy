#include <iostream>
using namespace std;

template<typename T>
T smallest(const T& first, const T& second) {
    if(first < second)
        return first;
    return second;
}

template<typename T>
T smallest(const T& first, const T& second, const T& third) {
    return smallest(smallest(first, second), third);
}

int main() {
    cout << smallest(1, 2, 3) << endl;
    cout << smallest(2.3, 1.5, 9.9) << endl;
    return 0;
}
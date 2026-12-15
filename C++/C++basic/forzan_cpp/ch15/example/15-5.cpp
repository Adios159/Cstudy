#include <iostream>
#include <string>
#include <cstring>
using namespace std;

template<typename T>
T smaller(const T& a, const T& b) {
    return (a < b) ? a : b;
}

template <>
const char* smaller(const char* const &first, const char* const &second) {
    if(strcmp(first, second) < 0) {
        return first;
    }
    return second;
}

int main() {
    string s1 = "Hello", s2 = "Hi";
    const char* s3 = "Bye";
    const char* s4 = "Bye bye";

    cout << smaller(s1, s2) << ' ' << smaller(s3, s4) << endl;
    return 0;
}
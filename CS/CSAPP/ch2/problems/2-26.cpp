#include <iostream>
#include <cstring>
using namespace std;

size_t strlen(const char *s);

short strlonger(char *s, char *t) {
    return strlen(s) > strlen(t);
}

int main() {
    char a[] = "ab";
    char b[] = "abcd";
    cout << strlonger(a, b) << '\n';
    cout << strlen(a) - strlen(b) << '\n';
}
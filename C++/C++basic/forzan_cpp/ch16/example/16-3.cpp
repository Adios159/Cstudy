#include <iostream>
using namespace std;

int main() {
    char c, pre = '\n';
    while(cin.get(c)) {
        if(pre == ' ' || pre == '\n') {
            cout.put(toupper(c));
        }
        else {
            cout.put(c);
        }
        pre = c;
    }
    return 0;
}
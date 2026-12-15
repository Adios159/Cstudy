#include <iostream>
using namespace std;

int quotient(int a, int b) {
    if(b == 0) {
        throw 0;
    }
    return a / b;
}

int main() {
    int num1, num2;
    for(int i = 0; i < 5; i++) {
        cin >> num1 >> num2;
        try {
            cout << quotient(num1, num2) << "\n";
        }
        catch(int ex) {
            cout << "dividing 0 is not definded\n";
        }
    }
    return 0;
}
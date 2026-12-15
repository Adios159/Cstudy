#include <iostream>
#include <stdexcept>
using namespace std;

int quotient(int a, int b) {
    if(b == 0) {
        throw invalid_argument("dividing 0 is not definded\n");
    }
    return a / b;
}

int main() {
    int num1, num2;
    for(int i = 0; i < 5; i++) {
        cin >> num1 >> num2;
        try {
            cout << "result: " << quotient(num1, num2) << "\n";
        }
        catch(invalid_argument ex) {
            cout << ex.what() << endl;
        }
    }
    return 0;
}
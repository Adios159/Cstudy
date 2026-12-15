#include <iostream>
using namespace std;

int main() {
    int num1, num2, res;
    for(int i = 0; i < 5; i++) {
        cin >> num1 >> num2;
        if(num2 == 0) {
            cout << "dividing 0 is not definded\n";
        }
        else {
            res = num1 / num2;
            cout << res << "\n";
        }
    }
    return 0;
}
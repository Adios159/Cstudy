#include <iostream>
using namespace std;

int main() {
    int num1, num2, res;
    for(int i = 0; i < 5; i++) {
        cin >> num1 >> num2;
        try {
            if(num2 == 0) {
                throw 0;
            }
            res = num1 / num2;
            cout << res << "\n";
        }
        catch(int x) {
            cout << "dividing 0 is not definded\n";
        }
    }
    return 0;
}
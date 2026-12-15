#include <iostream>
using namespace std;

int main() {
    int num1, num2, res;
    for(int i = 0; i < 5; i++) {
        cin >> num1 >> num2;
        res = num1 / num2;
        cout << res << "\n";
    }
    return 0;
}
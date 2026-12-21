#include <iostream>
using namespace std;

int my_power(int a, int b) {
    int ans = 1;
    for(int i = 0; i < b; i++) {
        ans *= a;
    }
    return ans;
}

void reverse_sign(int a, int b) {
    if(a == 0) {
        cout << a << endl;
        return;
    }
    int temp = my_power(2, b);
    cout << temp - a << endl;
} 

int main() {
    int a = 1, b = 4, c = 7, d = 10, e = 14;
    reverse_sign(a, 4);
    reverse_sign(b, 4);
    reverse_sign(c, 4);
    reverse_sign(d, 4);
    reverse_sign(e, 4);
    reverse_sign(0, 4);

    return 0;
}
#include <iostream>
using namespace std;

int B2U(int binary[], int length) {
    int ans = 0;
    long temp = 2 << (length - 2);
    for(int i = 0; i < length; i++) {
        ans += binary[i] * temp;
        temp /= 2;
    }
    return ans;
}

int main() {
    int data1[5] = {1, 0, 0, 1, 1};
    for(int i = 0; i < 5; i++) {
        cout << data1[i];
    }
    cout << endl;

    cout << B2U(data1, 5) << endl;
    return 0;

}
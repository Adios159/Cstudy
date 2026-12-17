#include <iostream>
using namespace std;

float sum_elements(float a[], unsigned int length) {
    int i;
    float result = 0.0;  //기존 코드: float result = 0
    for(i = 0; i < length; i++) {
        result += a[i];
    }
    return result;
}

int main() {
    float a[5] = {1.1, 2.2, 3.3, 4.4, 5.5};
    float b[0];

    cout << sum_elements(a, 5) << ' ' << sum_elements(b, 0) << endl;
    return 0;
}
#include <iostream>
using namespace std;

int tadd_ok(int x, int y) {
    // int sum = x + y;
    // return (sum - x == y) && (sum - y == x);
    if((x + y < -7) || (x + y > 7)) {
        return 0;
    } 
    return 1;
}

int main() {
    cout << (tadd_ok(1, 3) ? "Yes\n" : "No\n");
    cout << (tadd_ok(8, 3) ? "Yes\n" : "No\n");
    cout << (tadd_ok(-1, -3) ? "Yes\n" : "No\n");
    cout << (tadd_ok(-11, -3) ? "Yes\n" : "No\n");

    return 0;
}
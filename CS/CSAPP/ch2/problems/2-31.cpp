#include <iostream>
using namespace std;

int tadd_ok(int x, int y) {
    // int sum = x + y;
    // return (sum - x == y) && (sum - y == x);
    if((x + y < -8) || (x + y > 7)) {
        return 0;
    } 
    return 1;
}

int tsub_ok(int x, int y) {
    return tadd_ok(x, -y);
}

int main() {
    cout << (tsub_ok(1, 3) ? "Yes\n" : "No\n");
    cout << (tsub_ok(8, 3) ? "Yes\n" : "No\n");
    cout << (tsub_ok(-4, -3) ? "Yes\n" : "No\n");
    cout << (tsub_ok(-4, -5) ? "Yes\n" : "No\n");

    return 0;
}
// 4-3코드의 O(N) 버전 
#include <iostream>
#include <vector>
using namespace std;

void moving_average(const vector<double>& a, int n) {
    double partial_sum = 0.0;
    for(int i = 0; i < n - 1; i++) {
        partial_sum += a[i];
    }
    for(size_t i = n - 1; i < a.size(); i++) {
        partial_sum += a[i];
        cout << partial_sum / n << ' ';
        partial_sum -= a[i- n + 1];
    }
}

int main() {
    vector<double> data;
    data.push_back(1.1);
    data.push_back(2.1);
    data.push_back(3.2);
    data.push_back(4.3);
    data.push_back(5.4);
    data.push_back(6.5);
    data.push_back(7.6);
    data.push_back(8.7);
    data.push_back(9.8);
    data.push_back(1.4);
    data.push_back(5.3);
    data.push_back(4.1);

    moving_average(data, 5);
    cout << endl;
    return 0;
}
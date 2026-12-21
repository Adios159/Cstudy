// 실수 배열이 주어질 떄 각 위치에서의 M-이동 평균값 구하기
#include <iostream>
#include <vector>
using namespace std;

void moving_average(const vector<double>& a, int n) {
    int m = a.size();
    for(int i = n - 1; i < m; i++) {
        double partial_sum = 0;
        for(int j = 0; j < n; j++) {
            partial_sum += a[i - j];
        }
        cout << partial_sum / n << ' ';
    }
    cout << endl;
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

    moving_average(data, 4);
    return 0;
}
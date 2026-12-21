// 주어진 배역에서 가장 많이 등장하는 숫자 반환
// 만약 두가지 이상인 경우 아무거나 반환
#include <iostream>
#include <vector>
using namespace std;

int majority(const vector<int>& a) {
    int n = a.size();
    int majority = -1, count = 0;
    for(int i = 0; i < n; ++i) {
        int v = a[i], cnt = 0;
        for(int j = 0; j < n; ++j) {
            if(a[j] == v) {
                cnt++;
            }
        }
        // 지금까지 본 최대 반도보다 크면 갱신
        if(count < cnt) {
            count = cnt;
            majority = v;
        }
    }
    return majority;
}

int main() {
    vector<int> arr;
    arr.push_back(1);
    arr.push_back(1);
    arr.push_back(1);
    arr.push_back(1);
    arr.push_back(1);
    arr.push_back(4);
    arr.push_back(4);
    arr.push_back(3);
    arr.push_back(3);

    cout << majority(arr) << endl;
    return 0;
}
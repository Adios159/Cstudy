// 배열의 각 원소가 0~100사이의 값일 경우 가장 많이 등장하는 숫자 반환
#include <iostream>
#include <vector>
using namespace std;

int majority(const vector<int>& arr) {
    int n = arr.size();
    vector<int> count(101, 0);
    for(int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    int majority = 0;
    for(int i = 0; i <= 100; i++) {
        if(count[i] > count[majority]) {
            majority = i;
        }
    }
    return majority;
}   

int main() {
    vector<int> n;
    for(int i = 0; i < 5; i++) {
        n.push_back(i);
    }
    n.push_back(4);
    n.push_back(4);
    n.push_back(4);
    n.push_back(3);

    cout << majority(n) << endl;
    return 0;
}
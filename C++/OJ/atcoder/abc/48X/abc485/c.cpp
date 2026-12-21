#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    // 입출력 속도 향상
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> c(n);
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
    }

    const int INF = 1e9;
    vector<int> ans(n, INF);

    // 1. 왼쪽 -> 오른쪽 스캔
    int last_diff = -1;
    for (int i = 1; i < n; ++i) {
        if (c[i] != c[i - 1]) {
            last_diff = i - 1;
        }
        if (last_diff != -1) {
            ans[i] = min(ans[i], i - last_diff);
        }
    }

    // 2. 오른쪽 -> 왼쪽 스캔
    last_diff = -1;
    for (int i = n - 2; i >= 0; --i) {
        if (c[i] != c[i + 1]) {
            last_diff = i + 1;
        }
        if (last_diff != -1) {
            ans[i] = min(ans[i], last_diff - i);
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";

    return 0;
}
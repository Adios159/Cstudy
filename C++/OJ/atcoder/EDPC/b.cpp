#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<int> h(n);
    for (int i = 0; i < n; ++i) {
        cin >> h[i];
    }

    constexpr int INF = numeric_limits<int>::max();
    vector<int> dp(n, INF);
    dp[0] = 0;

    for (int i = 1; i < n; ++i) {
        int start = max(0, i - k);
        for (int j = start; j < i; ++j) {
            dp[i] = min(dp[i], dp[j] + abs(h[i] - h[j]));
        }
    }

    cout << dp[n - 1] << '\n';
    return 0;
}
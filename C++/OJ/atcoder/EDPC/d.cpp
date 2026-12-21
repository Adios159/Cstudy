#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int N, W;
    cin >> N >> W;

    vector<long long> dp(W + 1, 0);

    for (int i = 0; i < N; ++i) {
        int w;
        long long v;
        cin >> w >> v;

        for (int curr_w = W; curr_w >= w; --curr_w) {
            dp[curr_w] = max(dp[curr_w], dp[curr_w - w] + v);
        }
    }

    cout << dp[W] << "\n";
    return 0;
}
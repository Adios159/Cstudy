#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long l, r;
    if (!(cin >> n >> l >> r)) return 0;

    vector<long long> x(n), w(n);
    long long total_w = 0;
    long long total_wx = 0;

    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> w[i];
        total_w += w[i];
        total_wx += w[i] * x[i];
    }

    int valid_removals = 0;
    for (int i = 0; i < n; ++i) {
        long long rem_w = total_w - w[i];
        long long rem_wx = total_wx - w[i] * x[i];

        if (l * rem_w <= rem_wx && rem_wx <= r * rem_w) {
            ++valid_removals;
        }
    }

    cout << valid_removals << '\n';
    return 0;
}
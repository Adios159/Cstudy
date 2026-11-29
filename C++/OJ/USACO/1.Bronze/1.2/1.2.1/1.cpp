#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i];
    for (int i = 0; i < n; ++i) cin >> y[i];

    int max_dist_sq = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int dx = x[i] - x[j];
            int dy = y[i] - y[j];
            max_dist_sq = max(max_dist_sq, dx * dx + dy * dy);
        }
    }

    cout << max_dist_sq << "\n";
    return 0;
}
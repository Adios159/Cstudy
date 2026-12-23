#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
    }

    int ans = 0;

    for (int i = 0; i < n; ++i) {
        int sum = 0;
        for (int j = i; j < n; ++j) {
            sum += p[j];
            int count = j - i + 1;

            if (sum % count == 0) {
                int avg = sum / count;
                for (int k = i; k <= j; ++k) {
                    if (p[k] == avg) {
                        ans++;
                        break;
                    }
                }
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
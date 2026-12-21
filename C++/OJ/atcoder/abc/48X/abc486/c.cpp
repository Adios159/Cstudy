#include <iostream>
#include <string>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, K;
    string S;
    if (!(cin >> N >> K >> S)) return 0;

    int ans = 0;
    for (int i = 0; i < N; ++i) {
        if (S[i] == 'o') {
            if (i < K || S[i - K] == '.') {
                ans++;
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>

using namespace std;

int main() {
    freopen("diamond.in", "r", stdin);
    freopen("diamond.out", "w", stdout);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<int> diamonds(n);
    for (int i = 0; i < n; i++) {
        cin >> diamonds[i];
    }

    sort(diamonds.begin(), diamonds.end());

    int max_diamonds = 0;
    int right = 0;

    for (int left = 0; left < n; left++) {
        while (right < n && diamonds[right] - diamonds[left] <= k) {
            right++;
        }
        max_diamonds = max(max_diamonds, right - left);
    }

    cout << max_diamonds << "\n";
    return 0;
}
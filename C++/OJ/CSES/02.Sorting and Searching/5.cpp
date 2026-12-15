#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    // 입출력 속도 향상
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<pair<int, int>> events;
    events.reserve(2 * n);

    for (int i = 0; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        events.push_back({a, 1}); 
        events.push_back({b, -1}); 
    }

    sort(events.begin(), events.end());

    int current = 0;
    int max_customers = 0;

    for (const auto& event : events) {
        current += event.second;
        if (current > max_customers) {
            max_customers = current;
        }
    }

    cout << max_customers << "\n";

    return 0;
}
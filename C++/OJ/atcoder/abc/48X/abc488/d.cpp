#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> p(n + 1);
    vector<int> in_deg(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
        in_deg[p[i]]++;
    }

    // Peel off tree nodes not belonging to any cycle
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (in_deg[i] == 0) {
            q.push(i);
        }
    }

    vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        int v = p[u];
        if (--in_deg[v] == 0) {
            q.push(v);
        }
    }

    // Remaining nodes with in_deg > 0 form disjoint directed cycles.
    // Record each cycle node's unique predecessor on the cycle.
    vector<int> cycle_prev(n + 1, 0);
    vector<int> pos(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        if (in_deg[i] > 0) {
            pos[i] = i;
            cycle_prev[p[i]] = i;
        }
    }

    // Propagate effective cycle positions outward into the trees
    for (int idx = static_cast<int>(order.size()) - 1; idx >= 0; --idx) {
        int u = order[idx];
        pos[u] = cycle_prev[pos[p[u]]];
    }

    // Count nodes sharing the same effective cycle position
    vector<long long> cnt(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cnt[pos[i]]++;
    }

    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (cnt[i] >= 2) {
            ans += cnt[i] * (cnt[i] - 1) / 2;
        }
    }

    cout << ans << '\n';
    return 0;
}
#include <bits/stdc++.h>
using namespace std;

// ---------- 타입 별칭 ----------
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
typedef vector<pair<int, int>> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vl> vvl;
typedef string str;
typedef vector<bool> vb;

// ---------- 매크로 ----------
#define fastio ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()

// ---------- 상수 ----------
const int INF = 1e9;
const ll LLINF = 4e18;
const int MOD = 1e9 + 7;
const double PI = 3.14159265358979;

ll n, total_sum = 0;
ll min_diff = 4e18;
vl apple;

void solve(int idx, ll current_sum) {
    if (idx == n) {
        ll other_sum = total_sum - current_sum;
        min_diff = min(min_diff, abs(current_sum - other_sum));
        return;
    }

    // 1. idx번째 사과를 1번 그룹에 포함시키는 경우
    solve(idx + 1, current_sum + apple[idx]);

    // 2. idx번째 사과를 2번 그룹에 포함시키는 경우
    solve(idx + 1, current_sum);
}

int main() {
    fastio;
    cin >> n;
    apple.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> apple[i];
        total_sum += apple[i];
    }

    solve(0, 0);
    cout << min_diff << "\n";
    return 0;
}
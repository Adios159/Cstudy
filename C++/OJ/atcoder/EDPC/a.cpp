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

int main() {
    fastio;
    ll n;
    cin >> n;
    vl cost(n);
    for (int i = 0; i < n; i++) {
        cin >> cost[i];
    }

    vl dp(n, 0);
    dp[0] = 0;
    dp[1] = abs(cost[1] - cost[0]);

    for (int i = 2; i < n; i++) {
        ll one_step = dp[i - 1] + abs(cost[i] - cost[i - 1]);
        ll two_step = dp[i - 2] + abs(cost[i] - cost[i - 2]);
        dp[i] = min(one_step, two_step);
    }

    cout << dp[n - 1] << '\n';
    return 0;
}
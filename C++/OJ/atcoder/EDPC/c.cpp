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
    vl swim(n), insect(n), homework(n);
    for (int i = 0; i < n; i++) {
        cin >> swim[i] >> insect[i] >> homework[i];
    }

    vvl dp(n, vl(3, 0));

    dp[0][0] = swim[0];
    dp[0][1] = insect[0];
    dp[0][2] = homework[0];

    for (int i = 1; i < n; i++) {
        dp[i][0] = max(dp[i - 1][1], dp[i - 1][2]) + swim[i];
        dp[i][1] = max(dp[i - 1][0], dp[i - 1][2]) + insect[i];
        dp[i][2] = max(dp[i - 1][0], dp[i - 1][1]) + homework[i];
    }

    cout << max({dp[n - 1][0], dp[n - 1][1], dp[n - 1][2]}) << '\n';
    return 0;
}
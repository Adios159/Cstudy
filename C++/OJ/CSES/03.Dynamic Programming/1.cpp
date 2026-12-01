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
    long N;
    cin >> N;
    vl dp(1000001, 0);
    dp[1] = 1; dp[2] = 2; dp[3] = 4;
    dp[4] = 8; dp[5] = 16; dp[6] = 32;
    for(long i = 7; i <= N; i++) {
        for(long j = i - 6; j < i; j++) {
            dp[i] += dp[j];
            dp[i] = dp[i] % MOD;
        }
    }

    cout << dp[N] % MOD << '\n';
    return 0;
}
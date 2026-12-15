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
    long N, pivot = 0, cnt = 0;
    string S;
    cin >> N;
    cin >> S;
    
    for(int i = 0; i < S.size(); i++) {
        if(S[i] == '1') {
            cnt++;
        }
    }
    for(int i = 0; i < cnt; i++) {
        if(S[i] == '1') {
            pivot++;
        }
    }
    long ans = pivot;

    for(int i = cnt; i < N; i++) {
        if(S[i] == '1') pivot++;
        if(S[i - cnt] == '1') pivot--;
        ans = max(ans, pivot);
    }

    cout << cnt - ans << "\n";
    return 0;
}
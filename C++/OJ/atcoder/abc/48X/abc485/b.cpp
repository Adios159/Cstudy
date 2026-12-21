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
    int n, m;
    cin >> n >> m;
    vector<string> arr(n);
    string str;
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
        str = arr[i];
        if((str[0] == 'x') && (str[1] == 'x')) {
            cout << "Faucet " << i + 1 << '\n';
            return 0;
        }
    }
    string str1 = arr[0], str2 = arr[1];
    for(int i = 0; i < m; i++) {
        if((str1[i] == 'x') && (str2[i] == 'x')) {
            cout << "Drain " << i + 1 << '\n';
        }
    }
    return 0;
}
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
    freopen("cowsignal.in", "r", stdin);
    freopen("cowsignal.out", "w", stdout);
    int m, n, k;
    cin >> m >> n >> k;
    char sign[110][110];
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            char temp;
            cin >> temp;
            
            for (int r = 0; r < k; r++) {
                for (int c = 0; c < k; c++) {
                    sign[i * k + r][j * k + c] = temp;
                }
            }
        }
    }

    for (int i = 0; i < m * k; i++) {
        for (int j = 0; j < n * k; j++) {
            cout << sign[i][j];
        }
        cout << '\n';
    }

    return 0;
}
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
    ll total = n * (n + 1) / 2;
    if(total % 2 == 1) {
        cout << "NO\n";
        return 0; 
    }
    vl set1, set2;
    ll target = total / 2;
    for (ll i = n; i >= 1; --i) {
        if (i <= target) {
            set1.push_back(i);
            target -= i;
        } else {
            set2.push_back(i);
        }
    }

    cout << "YES\n" << set1.size() << "\n";
    for(size_t i = 0; i < set1.size(); i++) {
        cout << set1[i] << ' ';
    }
    cout << "\n" << set2.size() << "\n";
    for(size_t i = 0; i < set2.size(); i++) {
        cout << set2[i] << ' ';
    }
    cout << "\n";

    return 0;
}
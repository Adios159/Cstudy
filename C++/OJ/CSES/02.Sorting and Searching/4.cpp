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
    ll n, m;
    ll temp;
    cin >> n >> m;
    multiset<ll> ticket;
    vl people(m);

    for(ll i = 0; i < n; i++) {
        cin >> temp;
        ticket.insert(temp);
    }

    for(ll i = 0; i < m; i++) {
        cin >> people[i];
    }

    for(ll i = 0; i < m; i++) {
        auto it = ticket.upper_bound(people[i]);
        if (it != ticket.begin()) {
            auto it_prev = prev(it);
            cout << *it_prev << "\n";           
            ticket.erase(it_prev); 
        }
        else {
            cout << -1 << "\n";
        }
    }
    return 0;
}
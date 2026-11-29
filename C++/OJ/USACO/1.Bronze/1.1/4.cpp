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
    freopen("speeding.in", "r", stdin);
    freopen("speeding.out", "w", stdout);
    int A, B, M, N;
    cin >> A >> B;
    vi limit, curr, diff;

    for(int i = 0; i < A; i++) {
        cin >> M >> N;
        for(int j = 0; j < M; j++) {
            limit.push_back(N);
        }
    }

    for(int i = 0; i < B; i++) {
        cin >> M >> N;
        for(int j = 0; j < M; j++) {
            curr.push_back(N);
        }
    }

    for(int i = 0; i < 100; i++) {
        int differ = curr[i] - limit[i];
        if(differ < 0) {
            differ = 0;
        }
        diff.push_back(differ);
    }
    sort(rall(diff));
    cout << diff[0] << "\n";
    return 0;
}
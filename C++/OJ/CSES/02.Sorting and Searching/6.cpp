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

    int n;
    if (!(cin >> n)) return 0;

    vector<pair<int, int>> movies(n);
    for (int i = 0; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        movies[i] = {b, a};
    }

    sort(movies.begin(), movies.end());

    int count = 0;
    int current_end = 0;

    for (const auto& movie : movies) {
        int end_time = movie.first;
        int start_time = movie.second;

        if (start_time >= current_end) {
            count++;
            current_end = end_time;
        }
    }

    cout << count << '\n';

    return 0;
}
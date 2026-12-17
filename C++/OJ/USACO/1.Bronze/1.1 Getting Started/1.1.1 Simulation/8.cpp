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
    ifstream fin("traffic.in");
    ofstream fout("traffic.out");

    int N;
    fin >> N;

    vector<string> type(N);
    vector<int> low(N), high(N);

    for (int i = 0; i < N; i++) {
        fin >> type[i] >> low[i] >> high[i];
    }

    const int INF = 1e9;

    // 1. 1마일 지점 이전의 교통량 (역방향 탐색: N-1 -> 0)
    int a = -INF, b = INF;
    for (int i = N - 1; i >= 0; i--) {
        if (type[i] == "none") {
            a = max(a, low[i]);
            b = min(b, high[i]);
        } else if (type[i] == "off") {
            // 역방향에서는 off가 진입(+)
            a += low[i];
            b += high[i];
        } else if (type[i] == "on") {
            // 역방향에서는 on이 진출(-)
            a -= high[i];
            b -= low[i];
            a = max(0, a);
        }
    }
    fout << a << " " << b << "\n";

    // 2. N마일 지점 이후의 교통량 (정방향 탐색: 0 -> N-1)
    a = -INF;
    b = INF;
    for (int i = 0; i < N; i++) {
        if (type[i] == "none") {
            a = max(a, low[i]);
            b = min(b, high[i]);
        } else if (type[i] == "on") {
            a += low[i];
            b += high[i];
        } else if (type[i] == "off") {
            a -= high[i];
            b -= low[i];
            a = max(0, a);
        }
    }
    fout << a << " " << b << "\n";

    return 0;
}
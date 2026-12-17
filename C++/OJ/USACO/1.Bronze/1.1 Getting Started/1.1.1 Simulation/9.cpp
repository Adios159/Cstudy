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
    ifstream fin("cbarn.in");
    ofstream fout("cbarn.out");

    int n;
    ll cow = 0;
    fin >> n;
    vi room(n);
    for(int i = 0; i < n; i++) {
        fin >> room[i];
        cow += room[i];
    }
    ll minimum = LLINF, sum = 0;
    for(int i = 0; i < n; i++) {
        int idx =i, cnt = 0, temp = cow;
        sum = 0;
        while(cnt != n) {
            cnt++;
            sum += temp - room[idx];
            temp -= room[idx];
            idx = (idx + 1) % n;
        }
        minimum = min(sum, minimum);
    }
    fout << minimum << "\n";
    return 0;
}
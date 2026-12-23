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
#define rep(i, n) for (int i = 0; i < (n); ++i)
#define rrep(i, n) for (int i = (n) - 1; i >= 0; --i)
#define FOR(i, a, b) for (int i = (a); i < (b); ++i)

// ---------- 상수 ----------
const int INF = 1e9;
const ll LLINF = 4e18;
const int MOD = 1e9 + 7;
const double PI = 3.14159265358979;

int main() {
    fastio;
    ifstream fin("tttt.in");
    ofstream fout("tttt.out");

    char board[3][3];
    rep(i, 3) {
        rep(j, 3) {
            fin >> board[i][j]; 
        }
    }

    set<char> indiw;             
    set<pair<char, char>> teamw;  

    auto check = [&](char a, char b, char c) {
        set<char> s = {a, b, c};
        if (sz(s) == 1) {
            indiw.insert(*s.begin());
        } else if (sz(s) == 2) {
            teamw.insert({*s.begin(), *s.rbegin()});
        }
    };

    rep(i, 3) {
        check(board[i][0], board[i][1], board[i][2]); // 가로
        check(board[0][i], board[1][i], board[2][i]); // 세로
    }

    check(board[0][0], board[1][1], board[2][2]);
    check(board[0][2], board[1][1], board[2][0]);

    fout << sz(indiw) << '\n';
    fout << sz(teamw) << '\n';

    return 0;
}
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
#define SWAP(x, y, t) ((t) = (x), (x) = (y), (y) = (t))

// ---------- 상수 ----------
const int INF = 1e9;
const ll LLINF = 4e18;
const int MOD = 1e9 + 7;
const double PI = 3.14159265358979;

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    fastio;

    freopen("shell.in", "r", stdin);
    freopen("shell.out", "w", stdout);

    int n;
    cin >> n;

    vector<int> a(n), b(n), g(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i] >> b[i] >> g[i];
    }

    int max_score = 0;

    // 조약돌의 초기 위치가 1, 2, 3번인 경우를 각각 시뮬레이션
    for (int start_pos = 1; start_pos <= 3; start_pos++) {
        int current_pos = start_pos;
        int current_score = 0;

        for (int i = 0; i < n; i++) {
            // 조약돌이 있는 껍데기가 교환 대상이라면 위치 업데이트
            if (current_pos == a[i]) {
                current_pos = b[i];
            } else if (current_pos == b[i]) {
                current_pos = a[i];
            }

            // 엘시의 추측이 현재 조약돌 위치와 같으면 점수 증가
            if (current_pos == g[i]) {
                current_score++;
            }
        }

        max_score = max(max_score, current_score);
    }

    cout << max_score << "\n";

    return 0;
}
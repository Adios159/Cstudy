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

int ocean[101][101];
const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, T;
    if (!(cin >> H >> W >> T)) return 0;

    // 테두리를 해수면(0)으로 감싸기 위해 (H+2) x (W+2) 크기로 할당
    vector<vector<long long>> grid(H + 2, vector<long long>(W + 2, 0));
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            cin >> grid[i][j];
        }
    }

    
    // T일 동안 시뮬레이션 수행
    for (int day = 0; day < T; ++day) {
        vector<vector<long long>> next_grid = grid;

        for (int i = 1; i <= H; ++i) {
            for (int j = 1; j <= W; ++j) {
                if (grid[i][j] == 0) continue;

                int sea_cnt = 0;
                for (int d = 0; d < 4; ++d) {
                    int nr = i + dr[d];
                    int nc = j + dc[d];
                    if (grid[nr][nc] == 0) {
                        sea_cnt++;
                    }
                }

                next_grid[i][j] = max(0LL, grid[i][j] - sea_cnt);
            }
        }

        grid = move(next_grid);
    }

    long long total_height = 0;
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            total_height += grid[i][j];
        }
    }

    cout << total_height << '\n';

    return 0;
}
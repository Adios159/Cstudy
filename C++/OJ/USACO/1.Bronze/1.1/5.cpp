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
    freopen("lostcow.in", "r", stdin);
    freopen("lostcow.out", "w", stdout);

    int A, B;
    cin >> A >> B;
    int curr = A, temp = 1, total = 0;
    while (true) {
        int next_pos = A + temp; // 이번 단계의 목표 위치

        // 현재 위치(curr)와 목표 위치(next_pos) 사이에 B가 있는지 확인 (양방향 모두 처리)
        if ((curr <= B && B <= next_pos) || (next_pos <= B && B <= curr)) {
            total += abs(B - curr); // B까지만 이동하고 종료
            break;
        }

        // B를 만나지 못했으면 목표 위치까지 끝까지 이동
        total += abs(next_pos - curr);
        curr = next_pos; // 현재 위치 갱신
        temp *= -2;      // 방향 반전 및 거리 2배 증가
    }

    cout << total << "\n";
    return 0;
}
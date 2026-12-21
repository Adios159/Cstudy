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
    ll n, k, cnt = 0;
    cin >> n >> k;
    vl arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // 지금까지 등장한 원소들의 (값 % k) 빈도수를 저장
    unordered_map<ll, ll> rem_count;

    for (int j = 0; j < n; j++) {
        ll r = arr[j] % k;
        ll target = (k - r) % k; // 합쳐서 k의 배수가 되기 위해 필요한 나머지

        // 이전에 등장한 원소 중 target 나머지를 가진 개수만큼 좋은 쌍 형성 가능
        if (rem_count.count(target)) {
            cnt += rem_count[target];
        }

        // 현재 원소의 나머지를 맵에 기록
        rem_count[r]++;
    }

    cout << cnt << '\n';
    return 0;
}
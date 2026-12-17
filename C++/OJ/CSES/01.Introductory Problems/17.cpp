#include <iostream>
#include <string>

using namespace std;

string board[8];
bool used_col[8];
bool used_diag1[15]; // row + col
bool used_diag2[15]; // row - col + 7
int ans = 0;

void solve(int row) {
    if (row == 8) {
        ans++;
        return;
    }

    for (int col = 0; col < 8; col++) {
        // 금지된 칸이거나 이미 공격받는 열/대각선이면 스킵
        if (board[row][col] == '*' || used_col[col] || used_diag1[row + col] || used_diag2[row - col + 7]) {
            continue;
        }

        // 퀸 배치 (상태 마킹)
        used_col[col] = true;
        used_diag1[row + col] = true;
        used_diag2[row - col + 7] = true;

        solve(row + 1);

        // 백트래킹 (원상 복구)
        used_col[col] = false;
        used_diag1[row + col] = false;
        used_diag2[row - col + 7] = false;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 0; i < 8; i++) {
        cin >> board[i];
    }

    solve(0);
    cout << ans << '\n';

    return 0;
}
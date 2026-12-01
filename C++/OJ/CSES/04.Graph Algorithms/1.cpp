#include <iostream> // 표준 입출력 (cin, cout)
#include <vector>   // 동적 배열 (vector)
#include <string>   // 문자열 처리 (string)
#include <queue>    // BFS 탐색을 위한 큐 (queue)

using namespace std;

// 지도의 세로(n), 가로(m) 크기
int n, m;

// 2차원 지도를 저장할 문자열 배열 (예: grid[행][열])
vector<string> grid;

// 현재 위치 (x, y)에서 상, 하, 좌, 우 4방향으로 이동하기 위한 변화량 배열
// 순서대로: 위(-1, 0), 아래(+1, 0), 왼쪽(0, -1), 오른쪽(0, +1)
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

/**
 * 너비 우선 탐색(BFS) 함수
 * 시작점 (start_x, start_y)과 상하좌우로 연결된 모든 바닥('.')을 찾아
 * 벽('#')으로 덮어씌워 다시 탐색하지 않도록 방문 처리합니다.
 */
void bfs(int start_x, int start_y) {
    // 앞으로 방문할 좌표 (x, y)를 순서대로 저장할 큐 생성
    queue<pair<int, int>> q;

    // 1. 시작 좌표를 큐에 넣고, 즉시 벽('#')으로 바꿔 방문 표시
    q.push({start_x, start_y});
    grid[start_x][start_y] = '#';

    // 2. 큐가 빌 때까지(연결된 모든 바닥을 다 확인할 때까지) 반복
    while (!q.empty()) {
        // 큐의 맨 앞에 있는 현재 좌표를 꺼냄 (C++17 구조적 바인딩 문법)
        auto [x, y] = q.front();
        q.pop();

        // 3. 현재 위치에서 상, 하, 좌, 우 4방향을 차례대로 확인
        for (int dir = 0; dir < 4; dir++) {
            int nx = x + dx[dir]; // 다음 이동할 행(x) 좌표
            int ny = y + dy[dir]; // 다음 이동할 열(y) 좌표

            // [예외 1] 지도의 경계(0 ~ n-1, 0 ~ m-1)를 벗어나면 무시
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;

            // [예외 2] 원래 벽('#')이거나, 이미 방문해서 '#'으로 바뀐 칸이면 무시
            if (grid[nx][ny] == '#') continue;

            // [방문 처리] 연결된 새로운 바닥('.')을 발견했으므로:
            // 중복으로 큐에 들어가는 것을 막기 위해 큐에 넣기 '직전'에 미리 '#'으로 변경
            grid[nx][ny] = '#';
            q.push({nx, ny});
        }
    }
}

int main() {
    // 최대 1000x1000 크기의 지도를 빠르게 입력받기 위한 입출력 속도 향상 설정
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 1. 지도 크기 및 지도 데이터 입력
    cin >> n >> m;
    grid.resize(n); // n개의 행을 가질 수 있도록 벡터 크기 할당
    for (int i = 0; i < n; i++) {
        cin >> grid[i]; // 한 줄(길이 m의 문자열)씩 통째로 입력받음
    }

    int rooms = 0; // 총 방의 개수를 저장할 변수

    // 2. 지도의 왼쪽 위 (0, 0)부터 오른쪽 아래 (n-1, m-1)까지 모든 칸을 순회
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            // 아직 방문하지 않은 바닥('.')을 발견하면 새로운 방의 시작점임
            if (grid[i][j] == '.') {
                rooms++;    // 방 개수 1 증가
                bfs(i, j);  // 이 칸과 연결된 같은 방의 모든 바닥을 '#'으로 지워버림
            }
        }
    }

    // 3. 최종 계산된 방의 개수 출력
    cout << rooms << '\n';
    
    return 0;
}
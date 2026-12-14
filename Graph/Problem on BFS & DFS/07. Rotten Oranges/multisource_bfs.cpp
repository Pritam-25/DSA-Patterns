#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
  int orangesRotting(vector<vector<int>> &grid) {
    int minutes = 0;
    int n = grid.size();
    int m = grid[0].size();

    vector<vector<bool>> visited(n, vector<bool>(m, false));
    queue<pair<pair<int, int>, int>> q;

    int fresh = 0;

    for (int r = 0; r < n; r++) {
      for (int c = 0; c < m; c++) {
        if (grid[r][c] == 2) {
          q.push({{r, c}, 0});
          visited[r][c] = true;
        } else if (grid[r][c] == 1) {
          fresh++;
        }
      }
    }

    int rowDir[] = {-1, 1, 0, 0};
    int colDir[] = {0, 0, -1, 1};
    int minTime = INT_MAX;

    while (!q.empty()) {
      int row = q.front().first.first;
      int col = q.front().first.second;
      int time = q.front().second;

      q.pop();

      minTime = min(time, minTime);

      for (int i = 0; i < 4; i++) {
        int r = row + rowDir[i];
        int c = col + colDir[i];

        if (r > 0 && r <= n && c > 0 && c <= m && grid[r][c] == 1 &&
            !visited[r][c]) {
          q.push({{r, c}, time + 1});
          visited[r][c] = true;
          fresh--;
        }
      }
    }

    if (fresh)
      return -1;

    return minTime;
  }
};

int main() {
  vector<vector<int>> grid = {{2, 1, 1}, {1, 1, 0}, {0, 1, 1}};

  Solution sol;

  cout << sol.orangesRotting(grid) << endl;

  return 0;
}
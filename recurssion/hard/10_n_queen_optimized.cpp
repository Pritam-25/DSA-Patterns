#include <iostream>
using namespace std;

class Solution {
  void solve(int col, vector<string> &board, vector<vector<string>> &ans,
             vector<bool> &leftRow, vector<bool> &upperDiagonal,
             vector<bool> &lowerDiagonal, int n) {
    if (col == n) {
      ans.push_back(board);
      return;
    }

    for (int row = 0; row < n; row++) {
      if (!leftRow[row] && !upperDiagonal[n - 1 + col-row] &&
          !lowerDiagonal[row + col]) {
        board[row][col] = 'Q';
        leftRow[row] = upperDiagonal[n - 1 + col-row] =
            lowerDiagonal[row + col] = true;
        solve(col + 1, board, ans, leftRow, upperDiagonal, lowerDiagonal, n);
        board[row][col] = '.';
        leftRow[row] = upperDiagonal[n - 1 + col-row] =
            lowerDiagonal[row + col] = false;
      }
    }
  }

public:
  vector<vector<string>> solveNQueens(int n) {
    vector<vector<string>> ans;
    vector<string> board(n);
    string s(n, '.');

    for (int i = 0; i < n; i++) {
      board[i] = s;
    }

    vector<bool> leftRow(n, false), upperDiagonal(2 * n - 1, false),
        lowerDiagonal(2 * n - 1, false);

    solve(0, board, ans, leftRow, upperDiagonal, lowerDiagonal, n);

    return ans;
  }
};

int main() {
  Solution sol;

  int n = 4;
  vector<vector<string>> ans = sol.solveNQueens(n);

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cout << ans[i][j] << ", ";
    }
    cout << endl;
  }
  return 0;
}

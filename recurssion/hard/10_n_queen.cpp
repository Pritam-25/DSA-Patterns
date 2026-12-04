#include <iostream>
using namespace std;

class Solution {
private:
  bool isSafe(int row, int col, vector<string> &board, int n) {
    int dupRow = row;
    int dupCol = col;

    // check upper diagonal
    while (row >= 0 && col >= 0) {
      if (board[row][col] == 'Q')
        return false;
      row--;
      col--;
    }

    // check left row
    row = dupRow;
    col = dupCol;
    while (col >= 0) {
      if (board[row][col] == 'Q')
        return false;
      col--;
    }

    // check lower diagonal
    while (row < n && col >= 0) {
      if (board[row][col] == 'Q')
        return false;
      row++;
      col--;
    }

    return true;
  }

  void solve(int col, vector<string> &board, vector<vector<string>> &ans,
             int n) {
    if (col == n) {
      ans.push_back(board);
      return;
    }

    for (int row = 0; row < n; row++) {
      if (isSafe(row, col, board, n)) {
        board[row][col] = 'Q';
        solve(col + 1, board, ans, n);
        board[row][col] = '.';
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

    solve(0, board, ans, n);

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
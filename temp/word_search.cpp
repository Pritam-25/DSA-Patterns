#include <iostream>
#include <vector>
using namespace std;

class Solution {
private:
  int m, n;

  int d_row[4] = {0, 0, 1, -1};
  int d_col[4] = {1, -1, 0, 0};

  bool dfs(int row, int col, int index, string &word,
           vector<vector<char>> &board) {
    // Entire word has been matched
    if (index == word.size())
      return true;

    // Out of bounds
    if (row < 0 || col < 0 || row >= n || col >= m)
      return false;

    // Character mismatch or cell already visited
    if (board[row][col] != word[index] || board[row][col] == '#')
      return false;

    // Mark current cell as visited
    char temp = board[row][col];
    board[row][col] = '#';

    // Explore all four directions
    for (int i = 0; i < 4; i++) {
      int n_row = row + d_row[i];
      int n_col = col + d_col[i];

      if (dfs(n_row, n_col, index + 1, word, board))
        return true;
    }

    // Restore cell (backtracking)
    board[row][col] = temp;

    return false;
  }

public:
  bool exist(vector<vector<char>> &board, string word) {
    n = board.size();
    m = board[0].size();

    // Start DFS from every matching first character
    for (int r = 0; r < n; r++) {
      for (int c = 0; c < m; c++) {
        if (board[r][c] == word[0] && dfs(r, c, 0, word, board))
          return true;
      }
    }

    return false;
  }
};

int main() {
  Solution sol;

  vector<vector<char>> board = {
      {'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
  string word = "ABCCED";

  cout << sol.exist(board, word);
  return 0;
}
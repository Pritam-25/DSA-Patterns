# N-Queens Problem — Recursion + Backtracking

## Table of Contents

1. [Problem Statement](#problem-statement)
2. [Backtracking Idea](#backtracking-idea)
3. [Safety Checks](#safety-checks)
4. [Optimized Using Hashing](#optimized-using-hashing)
5. [Complexity Analysis](#complexity-analysis)
6. [Corrected C++ Code](#corrected-c-code)
7. [Common Mistakes](#common-mistakes)

## Problem Statement

The N-Queens problem asks us to place `N` queens on an `N x N` chessboard such that:

- No two queens share the same row.
- No two queens share the same column.
- No two queens share the same diagonal.

The board contains:

- `'Q'` for a queen
- `'.'` for an empty cell

For `N = 4`, the two valid boards are:

```text
.Q..
...Q
Q...
..Q.
```

```text
..Q.
Q...
...Q
.Q..
```

## Backtracking Idea

We place exactly one queen in each column.

At recursion level `col`:

1. Try placing a queen in every row of the current column.
2. Check whether the position is safe.
3. Place the queen.
4. Recursively solve the next column.
5. Remove the queen when returning from recursion.

The removal step is called backtracking.

```text
solve(col):
    if col == n:
        store the board
        return

    for every row:
        if position is safe:
            place queen
            solve(col + 1)
            remove queen
```

## Safety Checks

Since queens are placed from left to right, only the following directions need to be checked:

- Same row on the left
- Upper-left diagonal
- Lower-left diagonal

There is no need to check the right side because those columns are still empty.

A simplified safety function is:

```cpp
bool isSafe(int row, int col, vector<string> &board, int n) {
  // upper-left diagonal
  for (int r = row - 1, c = col - 1;
       r >= 0 && c >= 0;
       r--, c--) {
    if (board[r][c] == 'Q')
      return false;
  }

  // left row
  for (int c = col - 1; c >= 0; c--) {
    if (board[row][c] == 'Q')
      return false;
  }

  // lower-left diagonal
  for (int r = row + 1, c = col - 1;
       r < n && c >= 0;
       r++, c--) {
    if (board[r][c] == 'Q')
      return false;
  }

  return true;
}
```

## Optimized Using Hashing

Instead of scanning the board every time, we maintain three arrays:

- `leftRow[row]` — whether a row already contains a queen
- `upperDiagonal[index]` — whether a diagonal is occupied
- `lowerDiagonal[index]` — whether a diagonal is occupied

### Diagonal Indexing

For a cell `(row, col)`:

```cpp
row + col
```

identifies one diagonal.

```cpp
n - 1 + row - col
```

identifies the other diagonal.

There are `2 * n - 1` diagonals in each direction.

## Complexity Analysis

| Approach | Safety Check | Overall Search |
|---|---:|---:|
| Board scanning | `O(n)` | `O(n * n!)` |
| Hashing | `O(1)` | `O(n!)` |

Additional space:

- Board: `O(n²)`
- Hash arrays: `O(n)`
- Recursion stack: `O(n)`
- Stored answers: `O(number of solutions × n²)`

## Corrected C++ Code

```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Solution {
private:
  void solve(int col, vector<string> &board,
             vector<vector<string>> &ans,
             vector<bool> &leftRow,
             vector<bool> &upperDiagonal,
             vector<bool> &lowerDiagonal,
             int n) {
    if (col == n) {
      ans.push_back(board);
      return;
    }

    for (int row = 0; row < n; row++) {
      int diagonal1 = n - 1 + row - col;
      int diagonal2 = row + col;

      if (!leftRow[row] &&
          !upperDiagonal[diagonal1] &&
          !lowerDiagonal[diagonal2]) {

        board[row][col] = 'Q';

        leftRow[row] = true;
        upperDiagonal[diagonal1] = true;
        lowerDiagonal[diagonal2] = true;

        solve(col + 1, board, ans, leftRow,
              upperDiagonal, lowerDiagonal, n);

        board[row][col] = '.';

        leftRow[row] = false;
        upperDiagonal[diagonal1] = false;
        lowerDiagonal[diagonal2] = false;
      }
    }
  }

public:
  vector<vector<string>> solveNQueens(int n) {
    vector<vector<string>> ans;
    vector<string> board(n, string(n, '.'));

    vector<bool> leftRow(n, false);
    vector<bool> upperDiagonal(2 * n - 1, false);
    vector<bool> lowerDiagonal(2 * n - 1, false);

    solve(0, board, ans, leftRow,
          upperDiagonal, lowerDiagonal, n);

    return ans;
  }
};

int main() {
  Solution sol;

  int n = 4;
  vector<vector<string>> ans = sol.solveNQueens(n);

  cout << "Number of solutions: " << ans.size() << endl;

  for (const auto &board : ans) {
    for (const auto &row : board) {
      cout << row << endl;
    }

    cout << endl;
  }

  return 0;
}
```

## Common Mistakes

### 1. Missing headers

The program uses `vector` and `string`, so include:

```cpp
#include <string>
#include <vector>
```

### 2. Incorrect output loop

The number of solutions is not always equal to `n`.

For `n = 4`, there are only `2` solutions. Therefore, this is incorrect:

```cpp
for (int i = 0; i < n; i++)
```

Use:

```cpp
for (const auto &board : ans)
```

### 3. Forgetting to undo the move

After recursion, the queen and hash values must be reset:

```cpp
board[row][col] = '.';
leftRow[row] = false;
upperDiagonal[index] = false;
lowerDiagonal[index] = false;
```

### 4. Confusing diagonal formulas

The two valid formulas are:

```cpp
row + col
n - 1 + row - col
```

Both produce indices from `0` to `2 * n - 2`.

### 5. Special cases

- `n = 1` has one solution.
- `n = 2` has no solution.
- `n = 3` has no solution.
- Solutions exist for every `n >= 4`.

### Interview Summary

The main idea is:

> Place one queen column by column, check whether the position is valid, recursively continue, and remove the queen when backtracking.

Hashing improves the safety check from `O(n)` to `O(1)` by storing occupied rows and diagonals.
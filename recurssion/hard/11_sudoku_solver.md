# Sudoku Solver Using Recursion and Backtracking

## 1. Problem Statement

Given a partially filled `9 × 9` Sudoku board, fill each empty cell, represented by `'.'`, with a digit from `'1'` to `'9'`.

The completed board must satisfy these rules:

- Each row contains every digit from `1` to `9` exactly once.
- Each column contains every digit from `1` to `9` exactly once.
- Each `3 × 3` box contains every digit from `1` to `9` exactly once.

The solver modifies the board directly. It searches for one valid solution.

## 2. How Recursion and Backtracking Work

The solver processes the board one empty cell at a time.

For an empty cell, it tries each digit from `'1'` through `'9'`:

1. Check whether the digit is allowed in that cell.
2. If it is allowed, place it on the board.
3. Recursively attempt to solve the rest of the board.
4. If that attempt fails, restore the cell to `'.'` and try the next digit.

```cpp
board[row][col] = ch;

if (solve(board)) {
  return true;
}

board[row][col] = '.';
```

Resetting the cell is called **backtracking**. It lets the solver undo a choice that eventually leads to a dead end.

If every digit fails for the current empty cell, the current board state cannot lead to a solution, so the function returns `false`. That result tells the previous recursive call to undo its choice and try another digit.

When no empty cells remain, the board is solved, and the function returns `true`.

## 3. Checking Whether a Digit Is Allowed

A candidate digit is valid if it does not already appear in the cell’s row, column, or `3 × 3` box.

For a cell at `(row, col)`:

- `board[i][col]` checks the column.
- `board[row][i]` checks the row.
- `board[boxRow + i / 3][boxCol + i % 3]` checks the box.

The loop uses `i` from `0` to `8`, checking all nine positions in each group.

## 4. Calculating the `3 × 3` Box

The top-left corner of the cell’s box is:

```cpp
int boxRow = 3 * (row / 3);
int boxCol = 3 * (col / 3);
```

Integer division groups row and column indexes into bands of three. For example, rows `0`, `1`, and `2` all have `row / 3 == 0`, so their boxes start at row `0`.

Within the box, the offset for each `i` from `0` to `8` is:

```cpp
i / 3  // row offset: 0, 0, 0, 1, 1, 1, 2, 2, 2
i % 3  // col offset: 0, 1, 2, 0, 1, 2, 0, 1, 2
```

Together, these offsets visit the nine box cells row by row.

## 5. Complete C++ Code

```cpp
#include <vector>
using namespace std;

class Solution {
private:
  bool isValid(vector<vector<char>> &board,
               int row, int col, char ch) {
    int boxRow = 3 * (row / 3);
    int boxCol = 3 * (col / 3);

    for (int i = 0; i < 9; i++) {
      // Check the column.
      if (board[i][col] == ch) {
        return false;
      }

      // Check the row.
      if (board[row][i] == ch) {
        return false;
      }

      // Check the 3 x 3 box.
      if (board[boxRow + i / 3][boxCol + i % 3] == ch) {
        return false;
      }
    }

    return true;
  }

  bool solve(vector<vector<char>> &board) {
    for (int row = 0; row < 9; row++) {
      for (int col = 0; col < 9; col++) {
        if (board[row][col] == '.') {
          for (char ch = '1'; ch <= '9'; ch++) {
            if (isValid(board, row, col, ch)) {
              board[row][col] = ch;

              if (solve(board)) {
                return true;
              }

              // Undo the choice before trying another digit.
              board[row][col] = '.';
            }
          }

          // No digit works in this cell.
          return false;
        }
      }
    }

    // No empty cells remain.
    return true;
  }

public:
  void solveSudoku(vector<vector<char>> &board) {
    solve(board);
  }
};
```

## 6. Complexity Analysis

Let `E` be the number of empty cells.

- **Worst-case time:** `O(9^E)`. Each empty cell may have up to nine candidate digits. The validity check scans nine positions in the row, column, and box; since these sizes are fixed, each check takes constant time.
- **Space:** `O(E)` for the recursion stack in the deepest case. The board itself is modified in place and does not require a separate copy.

These are worst-case bounds. In practice, many candidate choices are rejected early, so the search often explores fewer possibilities.

## 7. General Notes

- This implementation assumes the starting board is a valid Sudoku puzzle with a solution.
- `solveSudoku` ignores the `bool` returned by `solve`. If callers need to know whether the puzzle was solved, they can return that result from `solveSudoku`.
- The solver returns as soon as it finds one solution. It does not determine whether the puzzle has multiple solutions.
- The solver scans from the beginning of the board to find the next empty cell. A more advanced version can choose the empty cell with the fewest valid candidates, which often reduces the search for difficult puzzles.
# Word Search — LeetCode 79

Topic: DFS · Backtracking · Matrix Traversal

## 1. Problem Statement

Given an `m × n` character matrix `board` and a string `word`, determine whether the word exists in the grid.

- Characters must be adjacent horizontally or vertically.
- The same cell cannot be used more than once in a single path.
- Return `true` if the word exists; otherwise, return `false`.

### Example

```cpp
board = {
    {'A', 'B', 'C', 'E'},
    {'S', 'F', 'C', 'S'},
    {'A', 'D', 'E', 'E'}
};

word = "ABCCED";

// Output: true
```

Path: `A → B → C → C → E → D`

## 2. Approach — DFS + Backtracking

The idea is to start DFS from every cell matching the first character of `word`.

At every recursive call:

1. Base case: If `index == word.size()`, the entire word is matched.
2. Boundary check: Return `false` if the current position is out of bounds.
3. Character check: Return `false` if the character doesn't match.
4. Mark visited: Replace the current character with `'#'`.
5. Explore: Recursively search in all four directions.
6. Backtrack: Restore the original character.
7. Return whether any direction successfully matches the word.

### Direction arrays

```cpp
int d_row[4] = {0, 0, 1, -1};
int d_col[4] = {1, -1, 0, 0};
```

| Direction | Row change | Column change |
| --------- | ---------- | ------------- |
| Right     | 0          | +1            |
| Left      | 0          | -1            |
| Down      | +1         | 0             |
| Up        | -1         | 0             |

## 3. C++ Implementation

### Version 1 — Standard Backtracking

```cpp
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
private:
    int m, n;

    int d_row[4] = {0, 0, 1, -1};
    int d_col[4] = {1, -1, 0, 0};

    bool dfs(int row, int col, int index, string& word,
             vector<vector<char>>& board) {
        // Entire word has been matched
        if (index == word.size())
            return true;

        // Out of bounds
        if (row < 0 || col < 0 || row >= m || col >= n)
            return false;

        // Character mismatch or already visited
        if (board[row][col] != word[index] || board[row][col] == '#')
            return false;

        // Mark current cell as visited
        char temp = board[row][col];
        board[row][col] = '#';

        // Explore all four directions
        for (int i = 0; i < 4; i++) {
            int nextRow = row + d_row[i];
            int nextCol = col + d_col[i];

            if (dfs(nextRow, nextCol, index + 1, word, board)) {
                board[row][col] = temp;
                return true;
            }
        }

        // Restore cell (backtracking)
        board[row][col] = temp;

        return false;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        m = board.size();
        n = board[0].size();

        for (int row = 0; row < m; row++) {
            for (int col = 0; col < n; col++) {
                if (board[row][col] == word[0] &&
                    dfs(row, col, 0, word, board))
                    return true;
            }
        }

        return false;
    }
};

int main() {
    Solution sol;

    vector<vector<char>> board = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}
    };

    string word = "ABCCED";

    cout << boolalpha << sol.exist(board, word);

    return 0;
}
```

### Important Backtracking Rule

Always restore the original cell before returning `true` or `false`.

```cpp
if (dfs(nextRow, nextCol, index + 1, word, board)) {
    board[row][col] = temp;  // Restore first
    return true;
}
```

Otherwise, the board remains modified when a successful recursive path is found.

## 4. Optimization — Frequency-Based Word Reversal

### Why is this optimization useful?

DFS starts from every cell matching `word[0]`.

If the first character occurs frequently, the algorithm explores many starting positions. We can reduce unnecessary searches by starting from the rarer endpoint of the word.

### Implementation

```cpp
int firstCount = 0, lastCount = 0;

for (auto& row : board) {
    for (char ch : row) {
        if (ch == word[0])
            firstCount++;

        if (ch == word.back())
            lastCount++;
    }
}

// Start searching from the rarer character
if (lastCount < firstCount)
    reverse(word.begin(), word.end());
```

### Example

```cpp
word = "ABCD"

Frequency:
A = 15 occurrences
D = 2 occurrences

Reverse:
word = "DCBA"
```

Now DFS starts from only 2 possible cells instead of 15.

Note: Reversing the word does not change the answer because a valid path can be traversed in either direction.

## 5. Optimized C++ Implementation

```cpp
class Solution {
private:
    int m, n;

    int d_row[4] = {0, 0, 1, -1};
    int d_col[4] = {1, -1, 0, 0};

    bool dfs(int row, int col, int index, string& word,
             vector<vector<char>>& board) {
        if (index == word.size())
            return true;

        // Out of bounds
        if (row < 0 || col < 0 || row >= m || col >= n)
            return false;

        // Character mismatch or already visited
        if (board[row][col] != word[index] || board[row][col] == '#')
            return false;

        char temp = board[row][col];
        board[row][col] = '#';

        for (int i = 0; i < 4; i++) {
            int nextRow = row + d_row[i];
            int nextCol = col + d_col[i];

            if (dfs(nextRow, nextCol, index + 1, word, board)) {
                board[row][col] = temp;
                return true;
            }
        }

        board[row][col] = temp;
        return false;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        m = board.size();
        n = board[0].size();

        if (word.empty())
            return true;

        if (word.size() > m * n)
            return false;

        int firstCount = 0, lastCount = 0;

        for (auto& row : board) {
            for (char ch : row) {
                if (ch == word[0])
                    firstCount++;

                if (ch == word.back())
                    lastCount++;
            }
        }

        // Reverse if the last character is rarer
        if (lastCount < firstCount)
            reverse(word.begin(), word.end());

        // Start DFS from every matching first character
        for (int row = 0; row < m; row++) {
            for (int col = 0; col < n; col++) {
                if (board[row][col] == word[0] &&
                    dfs(row, col, 0, word, board))
                    return true;
            }
        }

        return false;
    }
};
```

## 6. Complexity Analysis

Let:

- `m` = number of rows
- `n` = number of columns
- `L` = length of the word

### Time Complexity

$$
O(m \times n \times 3^{L})
$$

Explanation:

- We can start DFS from each of the `m × n` cells.
- The first character can explore up to 4 directions.
- Every subsequent character has at most 3 choices because the previous cell is visited.
- The recursion depth is at most `L`.

More precisely:

$$
O(mn \times 4 \times 3^{L-1})
$$

The frequency optimization improves practical performance but does not change the worst-case asymptotic complexity.

### Space Complexity

\\[ \boxed{O(L)} \\]

- Recursion stack: `O(L)`
- In-place visited marking: `O(1)` additional space per cell
- No separate visited matrix required

## 7. Common Mistakes

| Mistake                                  | Correct approach                            |
| ---------------------------------------- | ------------------------------------------- |
| Passing `word` by value                  | Pass `string&` or `const string&`           |
| Incorrect row/column boundaries          | `row >= m`, `col >= n`                      |
| Forgetting visited cells                 | Mark the current cell                       |
| Returning immediately without restoring  | Restore before every successful return      |
| Creating nested direction vectors in DFS | Use fixed direction arrays                  |
| Ignoring word length                     | If `word.size() > m × n`, return `false`    |
| Starting only from one cell              | Try all cells matching the first character  |
| Not optimizing starting positions        | Reverse word if its last character is rarer |

## 8. Quick Revision Sheet

Algorithm: DFS + Backtracking

Starting point: Every cell matching `word[0]`

Movement: Four directions

Visited marking: In-place `'#'`

Backtracking: Restore the original character

Optimization: Start from the rarer endpoint by reversing the word

Time complexity: `O(m × n × 3^L)`

Auxiliary space: `O(L)` — recursion stack

### Interview takeaway

> Word Search is a classic DFS + Backtracking on a 2D grid problem. Explore one path completely, mark visited cells to prevent reuse, and restore the board when returning from recursion. Frequency-based reversal is a useful pruning optimization to reduce unnecessary starting points.

# Flood Fill Algorithm — DFS and BFS

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [Understanding the Image as a Graph](#2-understanding-the-image-as-a-graph)
3. [DFS Approach](#3-dfs-approach)
4. [DFS C++ Code](#4-dfs-c-code)
5. [BFS Approach](#5-bfs-approach)
6. [BFS C++ Code](#6-bfs-c-code)
7. [Complexity Analysis](#7-complexity-analysis)
8. [Important Edge Cases](#8-important-edge-cases)
9. [Common Mistakes](#9-common-mistakes)
10. [Quick Revision](#10-quick-revision)

## 1. Problem Statement

You are given an image represented by a 2D grid of colors, a starting pixel `(sr, sc)`, and a `newColor`.

Recolor the starting pixel and every connected pixel that:

- has the same color as the starting pixel, and
- can be reached by moving up, down, left, or right.

The starting pixel’s original color is called the **starting color**.

### Example

```text
image = {
    {1, 1, 1},
    {1, 1, 0},
    {1, 0, 1}
}

Starting pixel = (1, 1)
New color = 2
```

The starting color is `1`. Recolor all `1`s connected to `(1, 1)`:

```text
{
    {2, 2, 2},
    {2, 2, 0},
    {2, 0, 1}
}
```

The `1` at the bottom-right stays unchanged because it is only diagonally connected.

## 2. Understanding the Image as a Graph

Think of every pixel as a vertex in a graph.

A pixel can have up to four neighbors:

```text
      Up
       |
Left — Pixel — Right
       |
     Down
```

An edge exists between two neighboring pixels when they have the same starting color.

Flood fill is therefore a connected-component traversal:

1. Start at `(sr, sc)`.
2. Visit only in-bounds neighbors with the starting color.
3. Recolor each visited pixel.

DFS and BFS both solve the problem.

## 3. DFS Approach

Depth-First Search explores one path as far as it can before returning.

### Steps

1. Save the starting pixel’s original color.
2. If the original color already equals `newColor`, return immediately.
3. Recolor the current pixel.
4. Recursively visit each valid neighbor that still has the original color.
5. Return the updated image.

### Why save the original color?

After a pixel is recolored, its grid value changes. We still need to know which neighboring pixels belonged to the original connected region, so we compare neighbors against the saved original color.

### Why return when both colors are equal?

If `newColor == originalColor`, recoloring makes no change. Without this check, a traversal that uses the grid color as its visited marker could keep revisiting pixels.

## 4. DFS C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    void dfs(int row, int col,
             vector<vector<int>>& image,
             int originalColor, int newColor) {
        int rows = image.size();
        int cols = image[0].size();

        // Stop if the pixel is outside the image
        // or does not belong to the starting region.
        if (row < 0 || row >= rows ||
            col < 0 || col >= cols ||
            image[row][col] != originalColor) {
            return;
        }

        // Recoloring also marks this pixel as visited.
        image[row][col] = newColor;

        // Explore the four neighboring pixels.
        dfs(row - 1, col, image, originalColor, newColor); // Up
        dfs(row + 1, col, image, originalColor, newColor); // Down
        dfs(row, col - 1, image, originalColor, newColor); // Left
        dfs(row, col + 1, image, originalColor, newColor); // Right
    }

public:
    vector<vector<int>> floodFill(vector<vector<int>>& image,
                                  int sr, int sc, int newColor) {
        int originalColor = image[sr][sc];

        // Prevent unnecessary traversal and repeated visits.
        if (originalColor == newColor) {
            return image;
        }

        dfs(sr, sc, image, originalColor, newColor);
        return image;
    }
};

int main() {
    vector<vector<int>> image = {
        {1, 1, 1},
        {1, 1, 0},
        {1, 0, 1}
    };

    Solution solution;
    vector<vector<int>> result =
        solution.floodFill(image, 1, 1, 2);

    for (const auto& row : result) {
        for (int color : row) {
            cout << color << " ";
        }
        cout << '\n';
    }

    return 0;
}
```

### Output

```text
2 2 2
2 2 0
2 0 1
```

## 5. BFS Approach

Breadth-First Search visits pixels in layers, using a queue.

### Steps

1. Save the starting pixel’s original color.
2. If it already equals `newColor`, return.
3. Recolor the starting pixel and add its position to a queue.
4. While the queue is not empty:
   - Remove a pixel.
   - Check its four neighbors.
   - For each in-bounds neighbor with the original color, recolor it and add it to the queue.
5. Return the updated image.

Recolor a pixel **when adding it to the queue**. This marks it visited, preventing it from being added more than once.

## 6. BFS C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image,
                                  int sr, int sc, int newColor) {
        int rows = image.size();
        int cols = image[0].size();
        int originalColor = image[sr][sc];

        if (originalColor == newColor) {
            return image;
        }

        queue<pair<int, int>> q;

        // Recolor when enqueuing so this pixel is marked visited.
        image[sr][sc] = newColor;
        q.push({sr, sc});

        // Up, down, left, right.
        int rowChange[] = {-1, 1, 0, 0};
        int colChange[] = {0, 0, -1, 1};

        while (!q.empty()) {
            auto [row, col] = q.front();
            q.pop();

            for (int direction = 0; direction < 4; direction++) {
                int nextRow = row + rowChange[direction];
                int nextCol = col + colChange[direction];

                bool insideImage =
                    nextRow >= 0 && nextRow < rows &&
                    nextCol >= 0 && nextCol < cols;

                if (insideImage &&
                    image[nextRow][nextCol] == originalColor) {
                    // Recolor now to avoid adding it more than once.
                    image[nextRow][nextCol] = newColor;
                    q.push({nextRow, nextCol});
                }
            }
        }

        return image;
    }
};

int main() {
    vector<vector<int>> image = {
        {1, 1, 1},
        {1, 1, 0},
        {1, 0, 1}
    };

    Solution solution;
    vector<vector<int>> result =
        solution.floodFill(image, 1, 1, 2);

    for (const auto& row : result) {
        for (int color : row) {
            cout << color << " ";
        }
        cout << '\n';
    }

    return 0;
}
```

## 7. Complexity Analysis

Let:

- `R` = number of rows
- `C` = number of columns
- `K` = number of pixels in the starting pixel’s connected region

Each pixel in that region is processed once, and each processing step checks four neighbors.

| Approach | Time | Extra space |
|---|---:|---:|
| DFS | `O(K)` | `O(K)` worst case |
| BFS | `O(K)` | `O(K)` worst case |

Since `K ≤ R × C`, the worst-case complexities are:

- **Time:** `O(R × C)`
- **Extra space:** `O(R × C)`

### DFS space detail

The recursive DFS uses the call stack. In the worst case, recursion can reach `K` pixels deep, so stack space is `O(K)`. For a very large image, recursion may exceed the available call stack.

### BFS space detail

The queue may hold up to `O(K)` pixels in the worst case.

The image is modified in place, so no separate `visited` matrix is needed. If you use a separate visited matrix instead, that matrix adds `O(R × C)` extra space.

## 8. Important Edge Cases

- **Starting color equals new color:** Return immediately. No pixels need changing.
- **Single pixel image:** Only the starting pixel can be recolored.
- **Starting pixel has no same-color neighbors:** Only that pixel changes.
- **Diagonal match:** Diagonal pixels are not included with four-direction movement.
- **Entire image has the starting color:** Every pixel is recolored.
- **Empty image or invalid coordinates:** Many coding challenge versions guarantee valid input. If your program may receive arbitrary input, check that the image is nonempty and `(sr, sc)` is in bounds before accessing `image[sr][sc]`.

## 9. Common Mistakes

- **Not saving the original color:** You need it to identify which neighbors belong to the starting region.
- **Forgetting the same-color check:** If the new color matches the original, early return to avoid unnecessary traversal.
- **Visiting diagonals by mistake:** Standard flood fill uses up, down, left, and right only.
- **Forgetting bounds checks:** A neighbor might lie outside the image.
- **Marking BFS pixels too late:** Recolor when enqueueing, so the same pixel cannot enter the queue repeatedly.
- **Using the wrong comparison after recoloring:** Compare candidate neighbors to the saved `originalColor`, not to the now-modified starting pixel.

## 10. Quick Revision

### DFS template

```cpp
void dfs(int row, int col) {
    if (outsideImage || image[row][col] != originalColor) {
        return;
    }

    image[row][col] = newColor;

    dfs(row - 1, col); // Up
    dfs(row + 1, col); // Down
    dfs(row, col - 1); // Left
    dfs(row, col + 1); // Right
}
```

### Remember

- Flood fill recolors the connected region containing the starting pixel.
- A pixel belongs to the region if it is reachable through same-color neighbors.
- Standard movement is four-directional.
- Save the starting pixel’s color before changing the image.
- Recoloring can serve as the visited mark.
- If `originalColor == newColor`, return immediately.
- **Time:** `O(R × C)` worst case.
- **Extra space:** `O(R × C)` worst case for either recursive DFS or BFS.
- Use BFS or iterative DFS when you want to avoid recursive call-stack depth.

**Core idea:** Traverse from the starting pixel, and recolor each reachable pixel that still has the original color.
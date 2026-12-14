#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
  void dfs(int row, int col, vector<vector<int>> &image, int originalColor,
           int newColor) {
    int rows = image.size();
    int cols = image[0].size();

    // Stop if the pixel is outside the image
    // or does not belong to the starting region.
    if (row < 0 || row >= rows || col < 0 || col >= cols ||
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
  vector<vector<int>> floodFill(vector<vector<int>> &image, int sr, int sc,
                                int newColor) {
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
  vector<vector<int>> image = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}};

  Solution solution;
  vector<vector<int>> result = solution.floodFill(image, 1, 1, 2);

  for (const auto &row : result) {
    for (int color : row) {
      cout << color << " ";
    }
    cout << '\n';
  }

  return 0;
}

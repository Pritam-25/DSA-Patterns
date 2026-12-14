#include <bits/stdc++.h>
#include <queue>
using namespace std;

class Solution {
public:
  int findCircleNum(vector<vector<int>> &isConnected) {
    int V = isConnected.size();
    // Create a visited array to keep track of visited vertices
    vector<bool> vis(V, false);

    int count = 0;

    // Try to start BFS from every city.
    for (int i = 0; i < V; i++) {
      // Skip the city if it already belongs to a province.
      if (vis[i])
        continue;

      count++;
      queue<int> q;

      // Mark the starting city as visited.
      vis[i] = true;

      // Push the starting city into the queue.
      q.push(i);

      // Process all cities in the current province.
      while (!q.empty()) {
        int city = q.front();
        q.pop();

        for (int nextCity = 0; nextCity < V; nextCity++) {
          // If connected and unvisited, add it to the same province.
          if (isConnected[city][nextCity] == 1 && !vis[nextCity]) {
            vis[nextCity] = true;
            q.push(nextCity);
          }
        }
      }
    }

    return count;
  }
};

int main() {
  vector<vector<int>> isConnected = {{1, 1, 0}, {1, 1, 0}, {0, 0, 1}};

  Solution sol;

  cout << sol.findCircleNum(isConnected);

  return 0;
}

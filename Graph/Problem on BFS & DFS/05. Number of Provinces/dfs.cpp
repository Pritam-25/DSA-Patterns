#include <bits/stdc++.h>
using namespace std;

class Solution {

private:
  void dfs(int city, vector<vector<int>> &adj, vector<bool> &vis) {
    // Mark the current city as visited
    vis[city] = true;

    int n = adj.size();

    // Check every city connected to the current city.
    for (int nextCity = 0; nextCity < n; nextCity++) {
      // If there is a connection and the city is not visited, visit it.
      if (adj[city][nextCity] == 1 && vis[nextCity] == 0) {
        dfs(nextCity, adj, vis);
      }
    }
  }

public:
  int findCircleNum(vector<vector<int>> &isConnected) {
    int V = isConnected.size();
    // Create a visited array to keep track of visited vertices
    vector<bool> vis(V, false);

    int count = 0;

    for (int i = 0; i < V; i++) {
      // Start DFS when an unvisited vertex is found
      if (!vis[i]) {
        count++;
        // Traverse all vertices belonging to the current component
        dfs(i, isConnected, vis);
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

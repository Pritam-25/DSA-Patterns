#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
  int spanningTree(int vertices, vector<vector<int>> &edges) {
    if (vertices == 0) {
      return 0;
    }

    // Each adjacency entry is {weight, neighbor}.
    vector<vector<pair<int, int>>> adj(vertices);

    for (int i = 0; i < edges.size(); i++) {
      int u = edges[i][0];
      int v = edges[i][1];
      int w = edges[i][2];

      adj[u].push_back({w, v});
      adj[v].push_back({w, u});
    }

    // Heap entries are {weight, node}.
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>>
        minHeap;

    vector<bool> inMST(vertices, false);
    int totalWeight = 0;
    int visitedCount = 0;

    minHeap.push({0, 0}); // Start from vertex 0.

    while (!minHeap.empty()) {
      int weight = minHeap.top().first;
      int node = minHeap.top().second;
      minHeap.pop();

      if (inMST[node]) {
        continue;
      }

      inMST[node] = true;
      visitedCount++;
      totalWeight += weight;

      for (int i = 0; i < adj[node].size(); i++) {
        int edgeWeight = adj[node][i].first;
        int neighbor = adj[node][i].second;

        if (!inMST[neighbor]) {
          minHeap.push({edgeWeight, neighbor});
        }
      }
    }

    // A disconnected graph has no MST.
    if (visitedCount != vertices) {
      return -1;
    }

    return totalWeight;
  }
};

int main() {
  int vertices = 4;

  vector<vector<int>> edges = {{0, 1, 1}, {1, 2, 2}, {2, 3, 3}, {0, 3, 4}};

  Solution solution;
  int mstWeight = solution.spanningTree(vertices, edges);

  if (mstWeight == -1) {
    cout << "MST does not exist; graph is disconnected.\n";
  } else {
    cout << "MST total weight: " << mstWeight << "\n";
  }

  return 0;
}
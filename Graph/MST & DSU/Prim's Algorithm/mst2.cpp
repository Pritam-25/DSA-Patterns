#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
  vector<vector<int>> spanningTree(int vertices, vector<vector<int>> &edges) {
    vector<vector<int>> mstEdges;

    if (vertices == 0) {
      return mstEdges;
    }

    // Each adjacency entry is {weight, neighbor}.
    vector<vector<pair<int, int>>> adj(vertices);

    for (const auto &edge : edges) {
      int u = edge[0];
      int v = edge[1];
      int w = edge[2];

      adj[u].push_back({w, v});
      adj[v].push_back({w, u});
    }

    // Heap entries are {weight, {node, parent}}.
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>,
                   greater<pair<int, pair<int, int>>>>
        minHeap;

    vector<bool> inMST(vertices, false);
    int visitedCount = 0;

    // Start from vertex 0; parent -1 means it has no parent edge.
    minHeap.push({0, {0, -1}});

    while (!minHeap.empty()) {
      auto entry = minHeap.top();

      int weight = entry.first;
      int node = entry.second.first;
      int parent = entry.second.second;

      minHeap.pop();

      if (inMST[node]) {
        continue;
      }

      inMST[node] = true;
      visitedCount++;

      // Every non-start vertex contributes its chosen edge to the MST.
      if (parent != -1) {
        mstEdges.push_back({parent, node, weight});
      }

      for (const auto &[edgeWeight, neighbor] : adj[node]) {

        if (!inMST[neighbor]) {
          minHeap.push({edgeWeight, {neighbor, node}});
        }
      }
    }

    // Discard the partial tree if the graph is disconnected.
    if (visitedCount != vertices) {
      return {};
    }

    return mstEdges;
  }
};

int main() {
  int vertices = 4;

  vector<vector<int>> edges = {{0, 1, 1}, {1, 2, 2}, {2, 3, 3}, {0, 3, 4}};

  Solution solution;
  vector<vector<int>> mst = solution.spanningTree(vertices, edges);

  if (vertices > 0 && mst.empty()) {
    cout << "MST does not exist; graph is disconnected.\n";
    return 0;
  }

  int totalWeight = 0;

  cout << "Edges in the MST:\n";

  for (int i = 0; i < mst.size(); i++) {
    int u = mst[i][0];
    int v = mst[i][1];
    int weight = mst[i][2];

    cout << u << " - " << v << " : " << weight << "\n";
    totalWeight += weight;
  }

  cout << "MST total weight: " << totalWeight << "\n";

  return 0;
}
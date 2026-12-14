#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

class DSU {
private:
  vector<int> parent;
  vector<int> size;

public:
  DSU(int n) : parent(n), size(n, 0) { iota(parent.begin(), parent.end(), 0); }

  int findParent(int node) {
    if (parent[node] == node)
      return node;

    parent[node] = findParent(parent[node]);

    return parent[node];
  }

  bool unite(int u, int v) {
    int rootU = findParent(u);
    int rootV = findParent(v);

    if (rootU == rootV)
      return false;

    if (size[rootU] < size[rootV])
      swap(rootU, rootV);

    parent[rootV] = rootU;

    size[rootU] += size[rootV];

    return true;
  }
};

class Solution {
public:
  vector<vector<int>> spanningTree(int vertices, vector<vector<int>> &edges) {
    vector<vector<int>> mst;

    sort(edges.begin(), edges.end(),
         [](const vector<int> &a, vector<int> &b) { return a[2] < b[2]; });

    DSU dsu(vertices);

    for (const auto &edge : edges) {
      int u = edge[0];
      int v = edge[1];
      int w = edge[2];

      if (dsu.unite(u, v))
        mst.push_back({u, v, w});

      if (mst.size() == vertices - 1)
        break;
    }

    return mst;
  }
};

int main() {
  int vertices = 4;

  vector<vector<int>> edges = {{0, 1, 1}, {1, 2, 2}, {2, 3, 3}, {0, 3, 4}};

  Solution solution;
  vector<vector<int>> mst = solution.spanningTree(vertices, edges);

  int weight = 0;

  cout << "Edges in the MST:" << endl;

  for (const auto &edge : mst) {
    int u = edge[0];
    int v = edge[1];
    int w = edge[2];

    cout << u << " - " << v << " : " << weight << endl;
    weight += w;
  }

  cout << "MST total weight: " << weight << endl;
  return 0;
}
# Kruskal’s Algorithm — Build and Print an MST

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [Core Idea](#2-core-idea)
3. [Algorithm Steps](#3-algorithm-steps)
4. [C++ Code: Return MST Edges and Print Their Sum](#4-c-code-return-mst-edges-and-print-their-sum)
5. [Walkthrough](#5-walkthrough)
6. [Complexity Analysis](#6-complexity-analysis)
7. [Common Mistakes](#7-common-mistakes)
8. [Quick Revision](#8-quick-revision)

## 1. Problem Statement

Given a connected, weighted, undirected graph, find a **Minimum Spanning Tree (MST)**.

An MST connects all vertices, has exactly `V - 1` edges, contains no cycles, and has the minimum possible total edge weight.

## 2. Core Idea

Kruskal’s algorithm sorts all edges by weight and considers them from lightest to heaviest. It adds an edge only if its endpoints are in different components. A **Disjoint Set Union (DSU)** structure tracks which vertices are already connected.

This implementation uses:

- Each edge as `{u, v, weight}`.
- A sorted copy of the input edges.
- `find()` to identify a vertex’s component representative.
- `unite()` to merge two different components.
- `mstEdges` to store each selected edge as `{u, v, weight}`.

## 3. Algorithm Steps

1. Sort all edges by increasing weight.
2. Initialize a DSU with each vertex in its own component.
3. Visit edges in sorted order.
4. If an edge’s endpoints have different representatives, add it to the MST and merge their components.
5. Stop after selecting `V - 1` edges.
6. If fewer than `V - 1` edges were selected, the graph is disconnected and has no MST.

## 4. C++ Code: Return MST Edges and Print Their Sum

This code uses **0-based vertex IDs** (`0` through `vertices - 1`).

```cpp
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

class DSU {
private:
  vector<int> parent;
  vector<int> rank;

public:
  DSU(int size) : parent(size), rank(size, 0) {
    iota(parent.begin(), parent.end(), 0);
  }

  int find(int node) {
    if (parent[node] != node) {
      parent[node] = find(parent[node]); // Path compression
    }
    return parent[node];
  }

  bool unite(int a, int b) {
    int rootA = find(a);
    int rootB = find(b);

    if (rootA == rootB) {
      return false; // They are already connected; adding this edge makes a cycle.
    }

    // Union by rank keeps the DSU trees shallow.
    if (rank[rootA] < rank[rootB]) {
      parent[rootA] = rootB;
    } else if (rank[rootA] > rank[rootB]) {
      parent[rootB] = rootA;
    } else {
      parent[rootB] = rootA;
      rank[rootA]++;
    }

    return true;
  }
};

class Solution {
public:
  vector<vector<int>> spanningTree(int vertices, vector<vector<int>> &edges) {
    vector<vector<int>> mstEdges;

    if (vertices <= 1) {
      return mstEdges;
    }

    // Sort a copy so the caller's edge list is left unchanged.
    vector<vector<int>> sortedEdges = edges;

    sort(sortedEdges.begin(), sortedEdges.end(),
         [](const vector<int> &a, const vector<int> &b) {
           return a[2] < b[2];
         });

    DSU dsu(vertices);

    for (const auto &edge : sortedEdges) {
      int u = edge[0];
      int v = edge[1];
      int weight = edge[2];

      if (dsu.unite(u, v)) {
        mstEdges.push_back({u, v, weight});

        if (mstEdges.size() == vertices - 1) {
          break;
        }
      }
    }

    // A spanning tree on V vertices must contain exactly V - 1 edges.
    if (mstEdges.size() != vertices - 1) {
      return {};
    }

    return mstEdges;
  }
};

int main() {
  int vertices = 4;

  vector<vector<int>> edges = {
      {0, 1, 1}, {1, 2, 2}, {2, 3, 3}, {0, 3, 4}};

  Solution solution;
  vector<vector<int>> mst = solution.spanningTree(vertices, edges);

  if (vertices > 1 && mst.empty()) {
    cout << "MST does not exist; graph is disconnected.\n";
    return 0;
  }

  int totalWeight = 0;

  cout << "Edges in the MST:\n";

  for (const auto &edge : mst) {
    int u = edge[0];
    int v = edge[1];
    int weight = edge[2];

    cout << u << " - " << v << " : " << weight << "\n";
    totalWeight += weight;
  }

  cout << "MST total weight: " << totalWeight << "\n";

  return 0;
}
```

For the example input, the program prints:

```text
Edges in the MST:
0 - 1 : 1
1 - 2 : 2
2 - 3 : 3
MST total weight: 6
```

`mstEdges` is the returned MST; `main` sums the third value in each returned edge to print the total weight.

## 5. Walkthrough

For the sample graph, Kruskal’s algorithm sorts the edges by weight:

```text
(0, 1, 1), (1, 2, 2), (2, 3, 3), (0, 3, 4)
```

1. Add `(0, 1)` with weight `1`; its endpoints are in different components.
2. Add `(1, 2)` with weight `2`; its endpoints are in different components.
3. Add `(2, 3)` with weight `3`; its endpoints are in different components.
4. Stop: the MST has `4 - 1 = 3` edges. The edge `(0, 3)` is not needed.

The selected edges total `1 + 2 + 3 = 6`.

## 6. Complexity Analysis

With sorting and a DSU using path compression and union by rank:

- **Time:** `O(E log E)` for sorting, plus near-constant amortized DSU operations.
- **Space:** `O(V + E)` when keeping a sorted copy of the edge list and the DSU.

## 7. Common Mistakes

- **Adding every edge:** an edge whose endpoints are already connected would create a cycle. Add it only when `unite()` succeeds.
- **Skipping DSU initialization:** each vertex must start in its own component.
- **Using a DSU without optimizations:** path compression and union by rank keep operations efficient.
- **Stopping after the wrong number of edges:** a spanning tree on `V` vertices has `V - 1` edges.
- **Treating a disconnected graph as having an MST:** check that exactly `V - 1` edges were selected.
- **Sorting the wrong field:** in this representation, the weight is `edge[2]`.

## 8. Quick Revision

```text
sort edges by weight
initialize DSU: each vertex is its own component

for each edge from lightest to heaviest:
    if endpoints are in different components:
        add edge to MST
        merge their components
    stop after V - 1 edges

if fewer than V - 1 edges were selected:
    graph is disconnected
```

Kruskal’s algorithm builds an MST by repeatedly choosing the cheapest edge that connects two different components.
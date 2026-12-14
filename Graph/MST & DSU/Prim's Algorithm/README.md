# Prim’s Algorithm — Build and Print an MST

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

Prim’s algorithm starts at one vertex and grows one tree. At each step, it chooses the cheapest edge from a vertex already in the tree to a vertex not yet in the tree.

This implementation uses:

- `adj[node]`: pairs stored as `{edgeWeight, neighbor}`.
- A min-priority queue storing `{edgeWeight, {node, parent}}`.
- `inMST[node]`: tracks whether a vertex has been added.
- `mstEdges`: stores each chosen edge as `{parent, node, edgeWeight}`.

The priority queue may contain multiple candidate edges to the same vertex. Once a vertex is added, `inMST` makes us skip any later candidates for it.

## 3. Algorithm Steps

1. Build an adjacency list. Since the graph is undirected, add each edge in both directions.
2. Put the starting vertex in the min-heap with weight `0` and parent `-1`.
3. Repeatedly remove the minimum-weight candidate.
4. If its vertex is already in the MST, skip it. Otherwise, add the vertex.
5. If it has a parent, save that parent edge in `mstEdges`.
6. Push each edge to a neighbor that is not yet in the MST.
7. If every vertex was reached, return the selected MST edges. Add their weights to get the total.

## 4. C++ Code: Return MST Edges and Print Their Sum

This code uses **0-based vertex IDs** (`0` through `vertices - 1`).

```cpp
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
```

For the example input, the program prints:

```text
Edges in the MST:
0 - 1 : 1
1 - 2 : 2
2 - 3 : 3
MST total weight: 6
```

![alt text](../Diagrams/mst-prim-corrected.webp)

`mstEdges` is the returned MST; `main` sums the third value in each returned edge to print the total weight.

## 5. Walkthrough

For the sample graph, Prim’s algorithm starts at vertex `0`:

1. Add edge `(0, 1)` with weight `1`.
2. From the reached vertices, add `(1, 2)` with weight `2`.
3. Add `(2, 3)` with weight `3`.
4. All four vertices are connected. The edge `(0, 3)` with weight `4` is not needed.

The chosen edges form a tree with `4 - 1 = 3` edges. Their total weight is `1 + 2 + 3 = 6`.

## 6. Complexity Analysis

With an adjacency list and a binary min-heap:

- **Time:** `O(E log V)`
- **Space:** `O(V + E)`

## 7. Common Mistakes

- **Looping over vertices while reading edges:** use `edges.size()` for the edge list.
- **Building only one direction:** add an undirected edge to both `adj[u]` and `adj[v]`.
- **Mixing up pair fields:** this code stores `{weight, neighbor}`, so use `edge.first` for weight and `edge.second` for neighbor.
- **Forgetting stale heap entries:** skip a popped node when `inMST[node]` is already true.
- **Treating a disconnected graph as having an MST:** check whether all vertices were reached.

## 8. Quick Revision

```text
adjacency pair = {weight, neighbor}
heap entry = {weight, {node, parent}}

pop the cheapest candidate
if node is already in MST: skip
otherwise add node and save its parent edge
push candidates to neighbors not yet in MST

return selected edges
sum returned edge weights for the MST total
```

Prim’s algorithm grows one tree by repeatedly selecting the cheapest edge that reaches a new vertex.

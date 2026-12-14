# 🕸️ Graph DFS Traversal

Depth First Search (DFS) is a graph traversal algorithm that explores one path completely before backtracking.

DFS uses:

- Recursion (call stack)
- Stack data structure internally
- Visited array to avoid cycles

## 📌 Graph Used

![Sample Graph](../Diagrams/sample_graph.dark.svg)

The graph used in this example:

```cpp
adj[1] = {2, 3};
adj[2] = {1, 5, 6};
adj[3] = {1, 4, 7};
adj[4] = {3, 8};
adj[5] = {2};
adj[6] = {2};
adj[7] = {3, 8};
adj[8] = {4, 7};
```

## 🧠 Core DFS Idea

DFS always tries to:

1. Visit current node
2. Go to an unvisited neighbor
3. Continue going deeper
4. If no unvisited neighbor exists → backtrack

## 🌊 DFS Traversal Order

Starting from node `1`:

```text
1 → 2 → 5 → 6 → 3 → 4 → 8 → 7
```

## ✅ DFS Code (Recursive)

```cpp
class Solution {
   public:
    void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited, vector<int>& ans) {
        // Mark the current node as visited and add it to the answer list
        visited[node] = true;
        ans.push_back(node);

        // Recur for all the vertices adjacent to this vertex
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, adj, visited, ans);
            }
        }
    }

    vector<int> dfsOfGraph(int V, vector<vector<int>>& adj) {
        vector<int> ans;
        vector<bool> visited(V, false);
        dfs(1, adj, visited, ans);  // start from node 1
        return ans;
    }
};
```

## 🌀 DFS Traversal Complete Dry Run

![Graph DFS Traversal dry run](../Diagrams/graph_dfs_traversal.dark.svg)

## 🌳 DFS Recursion Tree

![Graph DFS Traversal recursion tree](../Diagrams/dfs_traversal_recursion_tree.dark.svg)

## 🔥 How Backtracking Happens

A very important concept:

DFS does NOT explicitly write:

```cpp
if(node == NULL) return;
```

like binary trees.

Instead:

- DFS keeps visiting neighbors
- When all neighbors are visited:
  - the `for` loop finishes
  - function naturally ends
  - recursion returns automatically

That return is called:

```text
BACKTRACKING
```

## 🌳 Example of Backtracking

Suppose DFS path is:

```text
1 → 2 → 5
```

At node `5`:

```cpp
adj[5] = {2}
```

But node `2` is already visited.

So:

```cpp
for (neighbor : adj[5])
```

does nothing.

Function ends:

```cpp
dfs(5) returns
```

Control goes back to:

```cpp
dfs(2)
```

This is recursive backtracking.

## 📦 Call Stack Visualization

```text
dfs(1)
 └── dfs(2)
      └── dfs(5)

dfs(5) finished

Backtrack to dfs(2)
```

## 🚨 Why Visited Array is Important

Without visited array:

```text
3 → 4 → 8 → 7 → 3 → ...
```

DFS would run forever due to cycle.

So we use:

```cpp
vector<bool> visited(V, false);
```

## ⚡ Time Complexity

### DFS Complexity

```text
O(V + E)
```

Where:

- `V` = number of vertices
- `E` = number of edges

## 💾 Space Complexity

```text
O(V)
```

Used by:

- visited array
- recursion stack

## 🧠 Key Takeaways

- DFS goes deep before exploring siblings
- Recursion stack automatically handles backtracking
- Backtracking = recursive function return
- Visited array prevents infinite cycles
- DFS can be implemented using recursion or explicit stack

## 🔁 DFS vs BFS

| Feature         | DFS               | BFS                            |
| --------------- | ----------------- | ------------------------------ |
| Data Structure  | Stack / Recursion | Queue                          |
| Traversal Style | Deep first        | Level order                    |
| Backtracking    | Yes               | No                             |
| Shortest Path   | Not guaranteed    | Guaranteed in unweighted graph |
| Memory Usage    | Usually less      | Usually more                   |

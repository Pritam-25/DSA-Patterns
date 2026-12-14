# Number of Provinces (Count Connected Components)

## Problem

You are given an `n × n` matrix, `isConnected`, where:

- `isConnected[i][j] == 1` means city `i` is connected to city `j`.
- `isConnected[i][j] == 0` means they are not directly connected.

A **province** is a group of cities connected directly or through other cities. Return the number of provinces.

For example, if city 0 connects to city 1, and city 1 connects to city 2, all three cities belong to the same province—even if city 0 is not directly connected to city 2.

---

## Graph interpretation

Treat each city as a **vertex** and each connection as an **edge**.

The matrix is an **adjacency matrix**. For an undirected graph, it is usually symmetric:

```text
isConnected[i][j] == isConnected[j][i]
```

The answer is the number of **connected components** in the graph.

---

## Core idea

Use a `visited` array so that each city is processed only once.

Loop over every city:

1. If it is already visited, it belongs to a province found earlier.
2. If it is unvisited, a new province has been found. Increment the count.
3. Traverse from that city using DFS or BFS, marking every reachable city visited.

Each traversal finds one entire province.

---

# DFS solution

DFS (Depth-First Search) explores as far as possible along one path before returning. Here it is implemented recursively.

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    void dfs(int city,
             const vector<vector<int>>& isConnected,
             vector<bool>& visited) {
        visited[city] = true;

        // Check every possible city connected to this one.
        for (int nextCity = 0; nextCity < isConnected.size(); nextCity++) {
            if (isConnected[city][nextCity] == 1 &&
                !visited[nextCity]) {
                dfs(nextCity, isConnected, visited);
            }
        }
    }

public:
    int findCircleNum(const vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<bool> visited(n, false);
        int provinces = 0;

        for (int city = 0; city < n; city++) {
            if (!visited[city]) {
                provinces++;
                dfs(city, isConnected, visited);
            }
        }

        return provinces;
    }
};

int main() {
    vector<vector<int>> isConnected = {
        {1, 1, 0},
        {1, 1, 0},
        {0, 0, 1}
    };

    Solution solution;
    cout << solution.findCircleNum(isConnected) << '\n'; // Output: 2
    return 0;
}
```

### DFS walkthrough

For this matrix:

```text
1 1 0
1 1 0
0 0 1
```

- City 0 is unvisited, so start a province and run DFS.
- DFS visits city 0, then reaches and visits city 1.
- Cities 0 and 1 are now visited.
- The loop skips them and finds city 2 unvisited.
- Start another province; DFS visits city 2.
- The answer is `2`.

### DFS complexity

Let `V` be the number of cities.

- **Time:** `O(V²)`
  - For every visited city, DFS scans its entire row in the adjacency matrix.
  - There are at most `V` rows to scan, each containing `V` entries.
- **Visited array:** `O(V)`
- **Recursive call stack:** `O(V)` worst case, if all cities are in one long traversal chain.
- **Total extra space:** `O(V)`.

The input matrix itself takes `O(V²)` space, but it is provided as input and is not counted as extra space.

**Note:** Very large inputs can make recursive DFS run out of call stack space. An iterative DFS or BFS avoids recursion.

---

# BFS solution

BFS (Breadth-First Search) explores all immediate neighbors first, then moves outward. It uses a queue.

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findCircleNum(const vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<bool> visited(n, false);
        int provinces = 0;

        for (int city = 0; city < n; city++) {
            if (visited[city]) {
                continue;
            }

            provinces++;

            queue<int> q;
            visited[city] = true;
            q.push(city);

            while (!q.empty()) {
                int currentCity = q.front();
                q.pop();

                // Check every possible neighbor in the matrix.
                for (int nextCity = 0; nextCity < n; nextCity++) {
                    if (isConnected[currentCity][nextCity] == 1 &&
                        !visited[nextCity]) {
                        // Mark when adding to the queue to avoid duplicates.
                        visited[nextCity] = true;
                        q.push(nextCity);
                    }
                }
            }
        }

        return provinces;
    }
};

int main() {
    vector<vector<int>> isConnected = {
        {1, 1, 0},
        {1, 1, 0},
        {0, 0, 1}
    };

    Solution solution;
    cout << solution.findCircleNum(isConnected) << '\n'; // Output: 2
    return 0;
}
```

### Why mark a city visited when adding it to the queue?

A city might be reachable from more than one city in the same province. Marking it as visited immediately when it enters the queue prevents it from being added multiple times.

### BFS complexity

Let `V` be the number of cities.

- **Time:** `O(V²)`
  - Each city is removed from the queue at most once.
  - For each removed city, the algorithm scans all `V` possible neighbors.
- **Visited array:** `O(V)`
- **Queue:** `O(V)` worst case.
- **Total extra space:** `O(V)`.

---

## DFS vs. BFS

| Feature | DFS | BFS |
|---|---|---|
| Data structure | Recursion stack (or explicit stack) | Queue |
| Traversal style | Goes deep before returning | Visits neighbors level by level |
| Time with adjacency matrix | `O(V²)` | `O(V²)` |
| Extra space | `O(V)` | `O(V)` |
| Main consideration | Recursive version can use deep call stack | Queue uses heap memory |

For counting provinces, either approach works. Choose the one you find easier to follow; BFS is a good choice if you want to avoid recursive calls.

---

## Common mistakes

- **Counting every city as a province:** Connected cities belong to the same province. Traverse from each newly found city to mark its whole component.
- **Forgetting `visited`:** Without it, traversal can revisit cities repeatedly.
- **Incrementing the count for already visited cities:** Increment only when starting a traversal from an unvisited city.
- **Marking BFS cities too late:** Mark them visited when pushing them into the queue.
- **Confusing direct and indirect connections:** Two cities can belong to the same province through a path of other cities.
- **Assuming the diagonal creates extra provinces:** `isConnected[i][i]` is commonly `1`; it represents a city’s connection to itself and does not affect the count.

---

## Edge cases

- **No cities:** The loop runs zero times, so the answer is `0`.
- **One city:** The answer is `1`.
- **No connections between different cities:** Every city is its own province, so the answer is `V`.
- **All cities connected:** The answer is `1`.

**Key takeaway:** The number of provinces is the number of times you start DFS or BFS from an unvisited city.
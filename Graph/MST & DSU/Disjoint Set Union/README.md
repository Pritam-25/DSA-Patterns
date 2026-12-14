# Disjoint Set Union (DSU) / Union-Find

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [Core Concepts](#2-core-concepts)
3. [Path Compression](#3-path-compression)
4. [Union by Rank](#4-union-by-rank)
5. [Union by Size](#5-union-by-size)
6. [How the Structure Builds](#6-how-the-structure-builds)
7. [Complexity Analysis](#7-complexity-analysis)
8. [Common Mistakes](#8-common-mistakes)
9. [Quick Revision](#9-quick-revision)

## 1. Problem Statement

We have `n` elements, each starting in its own set. We need to merge sets and check whether two elements belong to the same set.

DSU supports two main operations:

- **Find:** Get the representative, or root, of the set containing an element.
- **Union:** Merge the sets containing two elements.

It is commonly used for connectivity problems and Kruskal’s minimum spanning tree algorithm. A standard DSU supports merging sets; it does not support splitting a set after a merge.

The examples below use **1-based node IDs**, from `1` to `n`.

## 2. Core Concepts

Each set is represented as a rooted tree. Every node stores a parent pointer. The root represents the set and is its own parent:

```text
parent[root] = root
```

To check whether `u` and `v` are in the same set, compare their roots:

```cpp
findParent(u) == findParent(v)
```

A representative is just an internal label. It is not necessarily the smallest element in the set.

## 3. Path Compression

When `findParent(node)` follows parent pointers to reach the root, **path compression** makes the visited nodes point directly to that root.

Before:

```text
4 → 3 → 1
```

After calling `findParent(4)`:

```text
4 → 1
3 → 1
```

This makes later find operations faster.

## 4. Union by Rank

**Rank** is an estimate used to keep the tree shallow. When merging two roots, attach the root with lower rank under the root with higher rank. If the ranks are equal, choose one root and increase its rank by one.

Rank is not necessarily the tree’s exact height after path compression.

### Complete C++ Code: Union by Rank + Path Compression

```cpp
#include <bits/stdc++.h>
using namespace std;

class DisjointSet {
private:
    vector<int> parent;
    vector<int> rankValue;

public:
    // Initializes one independent set for every node.
    DisjointSet(int n) {
        parent.resize(n + 1);
        rankValue.assign(n + 1, 0);

        // Make every node its own parent.
        for (int node = 1; node <= n; node++) {
            parent[node] = node;
        }
    }

    // Returns the representative using path compression.
    int findParent(int node) {
        // Base case: node is its own representative.
        if (parent[node] == node) {
            return node;
        }

        // Compress the path while finding the representative.
        parent[node] = findParent(parent[node]);

        return parent[node];
    }

    // Merges two sets using rank balancing.
    void unionByRank(int u, int v) {
        int rootU = findParent(u);
        int rootV = findParent(v);

        // Same representative means both nodes are already connected.
        if (rootU == rootV) {
            return;
        }

        // Keep the higher-rank root as the parent.
        if (rankValue[rootU] < rankValue[rootV]) {
            swap(rootU, rootV);
        }

        // Attach the lower-rank root to the higher-rank root.
        parent[rootV] = rootU;

        // Increase rank only when both ranks are equal.
        if (rankValue[rootU] == rankValue[rootV]) {
            rankValue[rootU]++;
        }
    }

    // Checks whether two nodes share one set.
    bool find(int u, int v) {
        return findParent(u) == findParent(v);
    }
};

// Driver code.
int main() {
    DisjointSet dsu(5);

    dsu.unionByRank(1, 2);
    dsu.unionByRank(2, 3);

    cout << boolalpha << dsu.find(1, 3) << "\n"; // true
    cout << boolalpha << dsu.find(1, 5) << "\n"; // false

    return 0;
}
```

**Key points:**

- Every rank starts at `0`.
- Always find the roots before linking.
- Increase rank only when the two roots have equal rank.
- After a merge, only the new root’s rank is used.

## 5. Union by Size

**Size** stores the number of elements in each component. Attach the smaller component under the larger one, then update the larger component’s size.

Only the root’s size should be used after a merge. A child root’s stored size may be stale.

### Complete C++ Code: Union by Size + Path Compression

```cpp
#include <bits/stdc++.h>
using namespace std;

class DisjointSet {
private:
    vector<int> parent;
    vector<int> componentSize;

public:
    // Initializes one independent set for every node.
    DisjointSet(int n) {
        parent.resize(n + 1);
        componentSize.assign(n + 1, 1);

        // Make every node its own parent.
        for (int node = 1; node <= n; node++) {
            parent[node] = node;
        }
    }

    // Returns the representative using path compression.
    int findParent(int node) {
        // Base case: node is its own representative.
        if (parent[node] == node) {
            return node;
        }

        // Compress the path while finding the representative.
        parent[node] = findParent(parent[node]);

        return parent[node];
    }

    // Merges two sets using component-size balancing.
    void unionBySize(int u, int v) {
        int rootU = findParent(u);
        int rootV = findParent(v);

        // Same representative means both nodes are already connected.
        if (rootU == rootV) {
            return;
        }

        // Keep the larger component as the main parent.
        if (componentSize[rootU] < componentSize[rootV]) {
            swap(rootU, rootV);
        }

        // Attach the smaller component to the larger component.
        parent[rootV] = rootU;

        // Update the size of the merged component.
        componentSize[rootU] += componentSize[rootV];
    }

    // Checks whether two nodes share one set.
    bool find(int u, int v) {
        return findParent(u) == findParent(v);
    }

    // Returns the number of nodes in one set.
    int componentSizeOf(int node) {
        return componentSize[findParent(node)];
    }
};

// Driver code.
int main() {
    DisjointSet dsu(5);

    dsu.unionBySize(1, 2);
    dsu.unionBySize(4, 5);
    dsu.unionBySize(2, 4);

    cout << boolalpha << dsu.find(1, 5) << "\n"; // true
    cout << dsu.componentSizeOf(1) << "\n";      // 4

    return 0;
}
```

**Key points:**

- Each component starts with size `1`.
- Compare the sizes of the roots.
- Attach the smaller component’s root below the larger component’s root.
- Add the smaller root’s size to the larger root’s size.

## 6. How the Structure Builds

For `n = 7`, start with seven separate sets, then perform:

```text
union(1, 2)
union(3, 4)
union(1, 3)
union(5, 6)
union(1, 5)
```

With union by size, one possible result is:

```text
          1
       /  |  \
      2   3   5
          |   |
          4   6

      7
```

Nodes `1` through `6` are in one component; node `7` remains separate. The exact root can vary when component sizes tie.

Now call `findParent(4)`. Before path compression, the path is `4 → 3 → 1`. The call returns root `1` and makes `4` point directly to `1`.

[View the visual walkthrough](../../../../visualizations/2026/12/06/01a24a5e-ee58-7050-850c-433756f9f3b7/dsu-build-visual.html).

## 7. Complexity Analysis

Let `m` be the number of operations and `n` the number of elements.

| Method | Cost per operation |
|---|---:|
| Basic DSU without balancing | Can be `O(n)` |
| Union by rank or size | `O(log n)` worst case |
| Union by rank or size with path compression | Amortized `O(α(n))` |

`α(n)` is the inverse Ackermann function. It grows so slowly that it is effectively a tiny constant for practical input sizes. Initializing the DSU takes `O(n)` time and space.

## 8. Common Mistakes

- **Linking the original nodes:** Find both roots first; link the roots.
- **Skipping the same-root check:** If the roots are equal, the nodes are already connected. Do not merge or update rank/size.
- **Updating the child’s size:** Add the child root’s size to the surviving root.
- **Treating rank as exact height:** Rank is a balancing estimate, especially after path compression.
- **Checking `parent[u] == parent[v]`:** Compare `findParent(u)` and `findParent(v)` instead.
- **Using invalid node IDs:** These examples accept IDs from `1` through `n`.
- **Expecting to undo a union:** Standard DSU cannot split a component.

## 9. Quick Revision

```text
findParent(x):
    if x is its own parent, return x
    otherwise find the root and compress the path

unionByRank(u, v):
    find both roots
    if roots are equal, stop
    attach lower rank under higher rank
    if ranks tied, increase the surviving root's rank

unionBySize(u, v):
    find both roots
    if roots are equal, stop
    attach smaller component under larger component
    add the sizes at the surviving root
```

- Use **union by rank** or **union by size** as the merge rule.
- Combine either rule with **path compression**.
- Both combinations support amortized `O(α(n))` operations.
- The two C++ implementations are alternatives; compile one at a time.
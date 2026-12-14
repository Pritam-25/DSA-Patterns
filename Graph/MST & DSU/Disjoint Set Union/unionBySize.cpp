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

    cout << boolalpha << dsu.find(1, 5) << "\n";
    cout << dsu.componentSizeOf(1) << "\n";

    return 0;
}
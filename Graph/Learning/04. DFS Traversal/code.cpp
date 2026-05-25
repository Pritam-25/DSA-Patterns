#include <bits/stdc++.h>
using namespace std;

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

int main() {
    int V = 9;
    vector<vector<int>> adj(V);

    adj[1] = {2, 3};
    adj[2] = {1, 5, 6};
    adj[3] = {1, 4, 7};
    adj[4] = {3, 8};
    adj[5] = {2};
    adj[6] = {2};
    adj[7] = {3, 8};
    adj[8] = {4, 7};

    Solution sol;
    vector<int> result = sol.dfsOfGraph(V, adj);
    cout << "DFS Traversal: ";
    for (int node : result) {
        cout << node << " ";
    }
    cout << endl;

    return 0;
}
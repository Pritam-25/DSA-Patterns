#include <bits/stdc++.h>
using namespace std;

class Solution {
    int dfs(int i, int j, vector<int>& arr, vector<vector<int>>& dp) {
        if (i == j) return 0;

        int minCost = INT_MAX;

        if (dp[i][j] != -1) return dp[i][j];

        for (int k = i; k < j; k++) {
            int leftCost = dfs(i, k, arr, dp);
            int rightCost = dfs(k + 1, j, arr, dp);
            int mergeCost = arr[i - 1] * arr[k] * arr[j];

            int cost = mergeCost + leftCost + rightCost;

            minCost = min(minCost, cost);
        }

        return dp[i][j] = minCost;
    }

   public:
    int matrixChainMultiplication(vector<int>& arr) {
        int n = arr.size();

        vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));

        return dfs(1, n - 1, arr, dp);
    }
};

int main() {
    Solution sol;

    vector<int> arr = {10, 20, 30, 40};
    cout << sol.matrixChainMultiplication(arr) << endl;

    return 0;
}
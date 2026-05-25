#include <bits/stdc++.h>
using namespace std;

class Solution {
    int dfs(int i, int j, vector<int>& cuts, vector<vector<int>>& dp) {
        // No cuts remaining
        if (i > j) return 0;

        // Already solved
        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        int minCost = INT_MAX;

        // Try every cut as first cut
        for (int k = i; k <= j; k++) {
            int leftCost = dfs(i, k - 1, cuts, dp);
            int rightCost = dfs(k + 1, j, cuts, dp);
            int currentCost = cuts[j + 1] - cuts[i - 1]; 

            int totalCost = currentCost + leftCost + rightCost;

            minCost = min(minCost, totalCost);
        }

        return dp[i][j] = minCost;
    }

   public:
    int minCost(int n, vector<int>& cuts) {
        cuts.push_back(0);
        cuts.push_back(n);

        sort(cuts.begin(), cuts.end());

        int totalCuts = cuts.size();

        vector<vector<int>> dp(totalCuts, vector<int>(totalCuts, -1));

        return dfs(1, totalCuts - 2, cuts, dp); // totalCuts - 2 because we are ignoring the first and last cut (0 and n)
    }
};

int main() {
    Solution sol;

    int n = 7;
    vector<int> cuts = {1, 3, 4, 5};
    cout << sol.minCost(n, cuts) << endl;

    return 0;
}
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int dfs(int index, int buy, vector<int>& prices, vector<vector<int>>& dp) {
        if (index == prices.size()) return 0;

        if (dp[index][buy] != -1) return dp[index][buy];

        // Can buy
        if (buy) {
            int buyStock = -prices[index] + dfs(index + 1, 0, prices, dp);
            int skip = dfs(index + 1, 1, prices, dp);

            return dp[index][buy] = max(buyStock, skip);
        }

        // Can sell
        int sellStock = prices[index] + dfs(index + 1, 1, prices, dp);
        int skip = dfs(index + 1, 0, prices, dp);

        return dp[index][buy] = max(sellStock, skip);
    }

   public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        vector<vector<int>> dp(n + 1, vector<int>(2, -1));
        return dfs(0, 1, prices, dp);
    }
};
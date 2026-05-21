#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int dfs(int index, int buy, int cap, vector<int>& prices, vector<vector<vector<int>>>& dp) {
        if (index == prices.size() || cap == 0) {
            return 0;
        }

        if (dp[index][buy][cap] != -1) {
            return dp[index][buy][cap];
        }

        // Can buy
        if (buy) {
            int buyStock = -prices[index] + dfs(index + 1, 0, cap, prices, dp);
            int skip = dfs(index + 1, 1, cap, prices, dp);

            return dp[index][buy][cap] = max(buyStock, skip);
        }

        // Can sell
        int sellStock = prices[index] + dfs(index + 1, 1, cap - 1, prices, dp);
        int hold = dfs(index + 1, 0, cap, prices, dp);

        return dp[index][buy][cap] = max(sellStock, hold);
    }

    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(2, vector<int>(3, -1)));

        return dfs(0, 1, 2, prices, dp);
    }
};

int main() {
    return 0;
}
#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();

        vector<vector<int>> dp(n + 1, vector<int>(2, 0));

        for (int index = n - 1; index >= 0; index--) {
            // Can buy
            dp[index][1] = max(-prices[index] + dp[index + 1][0], dp[index + 1][1]);

            // Can sell
            dp[index][0] = max(prices[index] + dp[index + 1][1], dp[index + 1][0]);
        }

        return dp[0][1];
    }
};
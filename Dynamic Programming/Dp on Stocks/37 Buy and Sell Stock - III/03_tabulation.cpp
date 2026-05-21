#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();

        vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(2, vector<int>(3, 0)));

        for (int index = n - 1; index >= 0; index--) {
            for (int cap = 1; cap <= 2; cap++) {
                // Can buy
                int buyStock = -prices[index] + dp[index + 1][0][cap];
                int skip = dp[index + 1][1][cap];

                dp[index][1][cap] = max(buyStock, skip);

                // Can sell
                int sellStock = prices[index] + dp[index + 1][1][cap - 1];
                int hold = dp[index + 1][0][cap];

                dp[index][0][cap] = max(sellStock, hold);
            }
        }

        return dp[0][1][2];
    }
};

int main() {
    return 0;
}
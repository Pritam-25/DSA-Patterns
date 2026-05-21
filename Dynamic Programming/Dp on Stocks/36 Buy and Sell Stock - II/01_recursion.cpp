#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int dfs(int index, int buy, vector<int>& prices) {
        // No days left
        if (index == prices.size()) return 0;

        // Can buy
        if (buy) {
            int buyStock = -prices[index] + dfs(index + 1, 0, prices);
            int skip = dfs(index + 1, 1, prices);

            return max(buyStock, skip);
        }

        // Can sell
        int sellStock = prices[index] + dfs(index + 1, 1, prices);
        int skip = dfs(index + 1, 0, prices);

        return max(sellStock, skip);
    }

    int maxProfit(vector<int>& prices) {
        return dfs(0, 1, prices);
    }
};
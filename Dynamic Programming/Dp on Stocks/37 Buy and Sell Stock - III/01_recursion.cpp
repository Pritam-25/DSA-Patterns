#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int dfs(int index, int buy, int cap, vector<int>& prices) {
        // No days left
        // OR no transactions left
        if (index == prices.size() || cap == 0) {
            return 0;
        }

        // Can buy
        if (buy) {
            int buyStock = -prices[index] + dfs(index + 1, 0, cap, prices);
            int skip = dfs(index + 1, 1, cap, prices);

            return max(buyStock, skip);
        }

        // Can sell
        int sellStock = prices[index] + dfs(index + 1, 1, cap - 1, prices);
        int hold = dfs(index + 1, 0, cap, prices);

        return max(sellStock, hold);
    }

    int maxProfit(vector<int>& prices) {
        return dfs(0, 1, 2, prices);
    }
};

int main() {
    Solution sol;
    
    return 0;
}
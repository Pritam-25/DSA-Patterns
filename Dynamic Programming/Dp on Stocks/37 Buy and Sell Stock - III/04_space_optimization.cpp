#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int maxProfit(vector<int>& prices) {
        vector<vector<int>> ahead(2, vector<int>(3, 0));
        vector<vector<int>> curr(2, vector<int>(3, 0));

        for (int index = prices.size() - 1; index >= 0; index--) {
            for (int cap = 1; cap <= 2; cap++) {
                // Buy
                int buyStock = -prices[index] + ahead[0][cap];
                int skipBuy = ahead[1][cap];

                curr[1][cap] = max(buyStock, skipBuy);

                // Sell
                int sellStock = prices[index] + ahead[1][cap - 1];
                int skipSell = ahead[0][cap];

                curr[0][cap] = max(sellStock, skipSell);
            }

            ahead = curr;
        }

        return ahead[1][2];
    }
};

int main() {
    return 0;
}
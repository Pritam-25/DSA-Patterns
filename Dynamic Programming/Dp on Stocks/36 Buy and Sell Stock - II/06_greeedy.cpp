#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int maxProfit(vector<int>& prices) {
        int profit = 0;

        for (int i = 1; i < prices.size(); i++) {
            if (prices[i] > prices[i - 1]) {
                profit += prices[i] - prices[i - 1];
            }
        }

        return profit;
    }
};

int main() {
    Solution sol;

    // vector<int> prices = {7, 1, 5, 3, 6, 4};
    vector<int> prices = {1, 3, 5, 7, 12};

    cout << sol.maxProfit(prices) << endl;
    return 0;
}

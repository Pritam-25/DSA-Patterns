#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int maxProfit(vector<int>& prices) {
        vector<int> next(2, 0);
        vector<int> curr(2, 0);

        for (int index = prices.size() - 1; index >= 0; index--) {
            // Buy state
            curr[1] = max(-prices[index] + next[0], next[1]);

            // Sell state
            curr[0] = max(prices[index] + next[1], next[0]);

            next = curr;
        }

        return next[1];
    }
};
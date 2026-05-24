#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int matrixChainMultiplication(vector<int>& arr) {
        int n = arr.size();

        vector<vector<int>> dp(n, vector<int>(n, 0));

        // base case: single matrix multiplication cost is 0
        for (int i = 1; i < n; i++) {
            dp[i][i] = 0;
        }

        // length of interval
        for (int len = 2; len < n; len++) {
            // starting index
            for (int i = 1; i + len - 1 < n; i++) {
                int j = i + len - 1;

                dp[i][j] = INT_MAX;

                // partition point
                for (int k = i; k < j; k++) {
                    int leftCost = dp[i][k];
                    int rightCost = dp[k + 1][j];
                    int mergeCost = arr[i - 1] * arr[k] * arr[j];

                    int totalCost = leftCost + rightCost + mergeCost;

                    dp[i][j] = min(dp[i][j], totalCost);
                }
            }
        }

        return dp[1][n - 1];
    }
};

int main() {
    Solution sol;

    vector<int> arr = {40, 20, 30, 10, 30};

    cout << sol.matrixChainMultiplication(arr);

    return 0;
}
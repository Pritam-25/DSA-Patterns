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

        // i goes backward
        for (int i = n - 1; i >= 1; i--) {
            // j goes forward
            for (int j = i + 1; j < n; j++) {
                dp[i][j] = INT_MAX;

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

    vector<int> arr = {10, 20, 30, 40};

    cout << sol.matrixChainMultiplication(arr);

    return 0;
}
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int dfs(int i, int j, vector<int>& arr) {
        if (i == j) return 0;

        int minCost = INT_MAX;

        for (int k = i; k < j; k++) {
            int leftCost = dfs(i, k, arr);
            int rightCost = dfs(k + 1, j, arr);
            int mergeCost = arr[i - 1] * arr[k] * arr[j];

            int cost = mergeCost + leftCost + rightCost;

            minCost = min(minCost, cost);
        }

        return minCost;
    }

   public:
    int matrixChainMultiplication(vector<int>& arr) {
        int n = arr.size();
        return dfs(1, n - 1, arr);
    }
};

int main() {
    Solution sol;

    vector<int> arr = {10, 20, 30, 40};
    cout << sol.matrixChainMultiplication(arr) << endl;

    return 0;
}
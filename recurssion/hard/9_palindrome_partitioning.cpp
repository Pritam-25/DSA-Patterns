#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int n;
    vector<vector<string>> result;

    bool isPalindrome(const string& s, int l, int r) {
        while (l < r) {
            if (s[l] != s[r])
                return false;

            l++;
            r--;
        }

        return true;
    }

    void dfs(int index, string& s, vector<string>& temp) {
        // All characters have been partitioned
        if (index == n) {
            result.push_back(temp);
            return;
        }

        for (int i = index; i < n; i++) {
            // Consider substring [index, i]
            if (isPalindrome(s, index, i)) {
                temp.push_back(s.substr(index, i - index + 1));

                dfs(i + 1, s, temp);

                // Backtracking
                temp.pop_back();
            }
        }
    }

public:
    vector<vector<string>> partition(string s) {
        result.clear();
        n = s.size();

        vector<string> temp;

        dfs(0, s, temp);

        return result;
    }
};

int main() {
    Solution sol;
    string s = "aab";

    for (const auto& partition : sol.partition(s)) {
        for (const auto& part : partition) {
            cout << part << " ";
        }
        cout << '\n';
    }

    return 0;
}
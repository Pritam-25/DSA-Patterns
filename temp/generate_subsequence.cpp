#include <iostream>
#include <vector>
using namespace std;

class Solution {
private:
  void generate_subsequence(int index, vector<int> &arr, vector<int> &ds) {
    if (index == arr.size()) {
      for (auto x : ds) {
        cout << x << " ";
      }
      cout << endl;
    }
  }

public:
  int main() {
    Solution sol;

    vector<int> arr = {1, 2, 3};
    vector<int> ds;

    sol.generate_subsequence(0, arr, ds);
    return 0;
  }
};

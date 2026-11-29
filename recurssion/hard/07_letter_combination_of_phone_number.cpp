#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
private:
  void solve(int index, string digits, string temp,
             unordered_map<char, string> &mp) {
    if (index >= digits.size()) {
      ans.push_back(temp);
      return;
    }

    char ch = digits[index];
    string str = mp[ch];

    for (int i = 0; i < str.size(); i++) {
      temp.push_back(str[i]);
      solve(index + 1, digits, temp, mp);
      temp.pop_back();
    }
  }

public:
  vector<string> ans;

  vector<string> letterCombinations(string digits) {
    if (digits.size() == 0)
      return {};

    unordered_map<char, string> mp;

    mp['2'] = "abc";
    mp['3'] = "def";
    mp['4'] = "ghi";
    mp['5'] = "jkl";
    mp['6'] = "mno";
    mp['7'] = "pqrs";
    mp['8'] = "tuv";
    mp['9'] = "wxyz";

    solve(0, digits, "", mp);

    return ans;
  }
};

int main() {
  Solution sol;
  string digits = "23";

  for (auto s : sol.letterCombinations(digits)) {
    cout << s << ", ";
  }
  return 0;
}

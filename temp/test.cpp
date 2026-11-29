#include <bits/stdc++.h>
using namespace std;

bool checkPalindrome(string s) {
  int n = s.size();

  int l = 0;
  int r = n - 1;

  while (l < r) {
    if (s[l] != s[r])
      return false;
    l++;
    r--;
  }

  return true;
}

int main() {
  string s = "madamp";

  cout << checkPalindrome(s) << endl;

  return 0;
}
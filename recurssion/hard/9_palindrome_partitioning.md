# Palindrome Partitioning — LeetCode 131

**Topic:** DFS · Backtracking · String Partitioning

## 1. Problem Statement

Given a string `s`, partition it such that every substring in the partition is a palindrome.

Return all possible palindrome partitioning combinations.

### Example

**Input:**
```cpp
s = "aab";
```

**Output:**
```cpp
[
    ["a", "a", "b"],
    ["aa", "b"]
]
```

**Explanation:**

- `"a" + "a" + "b"` — every substring is a palindrome.
- `"aa" + "b"` — every substring is also a palindrome.

---

## 2. Approach — DFS + Backtracking

The idea is to explore every possible partition starting from the current index.

At each recursive call:

1. Start from the current `index`.
2. Iterate through all possible ending positions `i`.
3. Extract the substring from `index` to `i`.
4. Check whether the substring is a palindrome.
5. If it is valid, add it to the current partition.
6. Recursively process the remaining string starting from `i + 1`.
7. Backtrack by removing the last selected substring.

### Important Variables

| Variable | Purpose |
|---|---|
| `index` | Starting position of the current substring |
| `i` | Ending position of the current substring |
| `temp` | Stores the current partition |
| `result` | Stores all valid partitions |

### Palindrome Checking

A substring is a palindrome if its characters are identical when read from both directions.

Use two pointers:

- `l` starts from the left.
- `r` starts from the right.
- Compare characters while `l < r`.
- If any characters differ, return `false`.
- Otherwise, return `true`.

---

## 3. C++ Implementation

### Version 1 — DFS + Backtracking

```cpp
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

        // Try every possible ending position
        for (int i = index; i < n; i++) {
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
```

---

## 4. Understanding the Recursion Tree

Consider:

```cpp
s = "aab";
```

The DFS explores the following possibilities:

```text
                         ""
                    index = 0
                   /         \
                 "a"         "aa"
              index = 1    index = 2
                /              \
              "a"              "b"
           index = 2        index = 3
              |                 |
             "b"              COMPLETE
          index = 3
              |
           COMPLETE
```

The resulting partitions are:

```cpp
["a", "a", "b"]
["aa", "b"]
```

### Why is `"ab"` not selected?

When `index = 1` and `i = 2`:

```cpp
s.substr(1, 2) = "ab";
```

Since `"ab"` is not a palindrome, the DFS skips this partition.

---

## 5. Important Backtracking Pattern

The most important part of this problem is:

```cpp
for (int i = index; i < n; i++) {

    if (isPalindrome(s, index, i)) {

        temp.push_back(s.substr(index, i - index + 1));

        dfs(i + 1, s, temp);

        temp.pop_back();
    }
}
```

### Why `dfs(i + 1, ...)`?

Suppose:

```cpp
s = "aab";
index = 0;
i = 1;
```

The selected substring is:

```cpp
"aa"
```

The next unprocessed character is at index `2`.

Therefore:

```cpp
dfs(i + 1, s, temp);
```

The next recursive call starts from index `2`.

**Remember:**

- `index` = starting position.
- `i` = ending position.
- `i + 1` = starting position of the next partition.

### Why `pop_back()`?

After exploring a selected substring, remove it before trying another partition.

For example:

```text
temp = ["a"]

Select another "a":
temp = ["a", "a"]

Explore the remaining string.

Backtrack:
temp = ["a"]
```

This ensures that each recursive branch maintains its own partition.

---

## 6. Base Case

```cpp
if (index == n) {
    result.push_back(temp);
    return;
}
```

When `index == n`, the entire string has been partitioned successfully.

Since every selected substring has already passed the palindrome check, the current partition is valid.

Store it in `result` and return.

---

## 7. Complexity Analysis

Let `n` be the length of the input string.

### Time Complexity

`O(n × 2^n)`

Explanation:

- There are `n - 1` possible positions where partitions can be made.
- Each position has two choices: partition or do not partition.
- Therefore, there can be up to `2^(n-1)` possible partitions.
- Palindrome checking and substring construction introduce additional work proportional to the string length.

The output itself can contain exponentially many partitions.

### Space Complexity

`O(n)` auxiliary space, excluding the output.

- Recursion stack: `O(n)`.
- Current partition (`temp`): `O(n)` total character storage.
- Additional palindrome-checking space: `O(1)`.

The result vector requires additional output-dependent space, which can be exponential.

---

## 8. Common Mistakes

| Mistake | Correct Approach |
|---|---|
| Using `s.substr(0, index)` | Use `s.substr(index, i - index + 1)` |
| Calling `dfs(index + 1, ...)` | Call `dfs(i + 1, ...)` |
| Starting DFS from index `1` | Start from index `0` |
| Forgetting the base-case return | Return after storing the partition |
| Forgetting `temp.pop_back()` | Backtrack after every recursive call |
| Checking the entire string instead of the selected substring | Check `s[index...i]` |
| Passing strings by value unnecessarily to palindrome checking | Use `const string&` |

---

## 9. Quick Revision Sheet

| Property | Description |
|---|---|
| Algorithm | DFS + Backtracking |
| Input | String |
| Starting index | `0` |
| Partition range | `[index, i]` |
| Validity condition | Substring must be a palindrome |
| Recursive call | `dfs(i + 1, ...)` |
| Backtracking | `temp.pop_back()` |
| Base case | `index == n` |
| Time complexity | `O(n × 2^n)` |
| Auxiliary space | `O(n)` excluding output |

### Interview Takeaway

Palindrome Partitioning is a classic string partitioning problem using DFS and Backtracking.

At each index, try every possible ending position. Select only palindromic substrings, recursively process the remaining string, and backtrack after each choice.

**The key pattern to remember is:**

```cpp
for (int i = index; i < n; i++) {
    if (isValid(index, i)) {
        temp.push_back(...);

        dfs(i + 1, ...);

        temp.pop_back();
    }
}
```

This pattern is reusable in many string partitioning and combination-generation problems.
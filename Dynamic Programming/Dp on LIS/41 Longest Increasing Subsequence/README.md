# 📈 Longest Increasing Subsequence (LIS)

The **Longest Increasing Subsequence** problem is one of the most important Dynamic Programming problems.

A **subsequence** means:

* elements remain in the **same order**
* but elements may be skipped

Example:

```txt
Array = [10, 9, 2, 5, 3, 7, 101, 18]

Possible subsequences:
[10, 101]
[2, 5, 7, 101]
[2, 3, 7, 18]
```

The **Longest Increasing Subsequence** is:

```txt
[2, 5, 7, 101]
Length = 4
```

The sequence must be:

* strictly increasing
* not necessarily contiguous ([Codecademy][1])

---

# 🧠 Problem Statement

Given an integer array `nums`,
return the **length** of the longest strictly increasing subsequence.

---

# 🔥 Example

```txt
Input:
nums = [10,9,2,5,3,7,101,18]

Output:
4
```

Explanation:

```txt
Longest Increasing Subsequence:
[2,3,7,101]
```

---

# ⚠️ Subsequence vs Subarray

| Type        | Continuous? |
| ----------- | ----------- |
| Subarray    | ✅ Yes       |
| Subsequence | ❌ No        |

Example:

```txt
Array = [1,2,3,4]

Subarray:
[2,3]

Subsequence:
[1,3,4]
```

---

# 🧩 Why Greedy Fails

Example:

```txt
[3, 10, 2, 1, 20]
```

If we greedily choose large numbers early:

```txt
3 → 10
```

Later:

```txt
2 and 1 cannot be used
```

But optimal LIS:

```txt
3 → 10 → 20
Length = 3
```

We need to explore multiple possibilities.

That is why:

* recursion
* DP
* binary search optimization

are used.

---

# 🌳 Recursive Thinking

At every index we have two choices:

1. Take current element
2. Skip current element

But we can take current element only if:

```txt
nums[index] > previous_taken_element
```

---

# 🧠 State Definition

We define:

```txt
f(index, prevIndex)
```

Meaning:

```txt
Longest LIS starting from index
when previous chosen element index = prevIndex
```

---

# 🌳 Recursion Tree

Example:

```txt
nums = [3,1,2]
```

```mermaid
graph TD

A["f(0,-1)"]

A -->|"take 3"| B["f(1,0)"]
A -->|"skip 3"| C["f(1,-1)"]

B -->|"skip 1"| D["f(2,0)"]

D -->|"skip 2"| E["0"]

C -->|"take 1"| F["f(2,1)"]
C -->|"skip 1"| G["f(2,-1)"]

F -->|"take 2"| H["1"]

G -->|"take 2"| I["1"]
```

---

# 🧠 Recursive Formula

If we skip current element:

```txt
notTake = f(index + 1, prevIndex)
```

If we take current element:

```txt
take = 1 + f(index + 1, index)
```

Final answer:

```txt
max(take, notTake)
```

---

# ❌ Pure Recursion

## ✅ C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int dfs(int index, int prevIndex,
            vector<int>& nums) {

        // Reached end
        if (index == nums.size()) {
            return 0;
        }

        // Skip current element
        int notTake =
            dfs(index + 1, prevIndex, nums);

        // Take current element
        int take = 0;

        if (prevIndex == -1 ||
            nums[index] > nums[prevIndex]) {

            take = 1 +
                   dfs(index + 1, index, nums);
        }

        return max(take, notTake);
    }

    int lengthOfLIS(vector<int>& nums) {
        return dfs(0, -1, nums);
    }
};
```

---

# ⏱️ Complexity

| Type  | Complexity           |
| ----- | -------------------- |
| Time  | O(2^N)               |
| Space | O(N) recursion stack |

Very slow because of overlapping subproblems.

---

# 💾 Memoization (Top Down DP)

We store already computed states.

---

# 🧠 DP Table

```txt
dp[index][prevIndex + 1]
```

Why `+1`?

Because:

```txt
prevIndex can be -1
```

Array index cannot be negative.

---

# ✅ Memoization Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int dfs(int index, int prevIndex,
            vector<int>& nums,
            vector<vector<int>>& dp) {

        // End reached
        if (index == nums.size()) {
            return 0;
        }

        // Already solved
        if (dp[index][prevIndex + 1] != -1) {
            return dp[index][prevIndex + 1];
        }

        // Skip current element
        int notTake =
            dfs(index + 1, prevIndex,
                nums, dp);

        // Take current element
        int take = 0;

        if (prevIndex == -1 ||
            nums[index] > nums[prevIndex]) {

            take = 1 +
                   dfs(index + 1, index,
                       nums, dp);
        }

        return dp[index][prevIndex + 1] =
                   max(take, notTake);
    }

    int lengthOfLIS(vector<int>& nums) {

        int n = nums.size();

        vector<vector<int>> dp(
            n, vector<int>(n + 1, -1));

        return dfs(0, -1, nums, dp);
    }
};
```

---

# ⏱️ Complexity

| Type  | Complexity        |
| ----- | ----------------- |
| Time  | O(N²)             |
| Space | O(N²) + recursion |

---

# 🔄 Tabulation (Bottom Up DP)

We convert recursion into loops.

---

# 🧠 Transition

```txt
dp[index][prev+1]
```

depends on:

```txt
dp[index+1][...]
```

So we iterate backward.

---

# ✅ Tabulation Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int lengthOfLIS(vector<int>& nums) {

        int n = nums.size();

        vector<vector<int>> dp(
            n + 1, vector<int>(n + 1, 0));

        for (int index = n - 1;
             index >= 0;
             index--) {

            for (int prevIndex = index - 1;
                 prevIndex >= -1;
                 prevIndex--) {

                int notTake =
                    dp[index + 1][prevIndex + 1];

                int take = 0;

                if (prevIndex == -1 ||
                    nums[index] > nums[prevIndex]) {

                    take = 1 +
                           dp[index + 1][index + 1];
                }

                dp[index][prevIndex + 1] =
                    max(take, notTake);
            }
        }

        return dp[0][0];
    }
};
```

---

# ⏱️ Complexity

| Type  | Complexity |
| ----- | ---------- |
| Time  | O(N²)      |
| Space | O(N²)      |

---

# ⚡ Classic 1D DP Optimization

This is the most famous LIS DP solution.

---

# 🧠 Idea

Define:

```txt
dp[i] =
Length of LIS ending at index i
```

Initially:

```txt
Every element itself is LIS of length 1
```

So:

```txt
dp[i] = 1
```

---

# 🔄 Transition

For every previous index:

```txt
if nums[i] > nums[prev]
```

Then:

```txt
dp[i] = max(dp[i], dp[prev] + 1)
```

---

# 🌳 Visualization

Example:

```txt
nums = [10,9,2,5,3,7,101,18]
```

| Index | Value | DP |
| ----- | ----- | -- |
| 0     | 10    | 1  |
| 1     | 9     | 1  |
| 2     | 2     | 1  |
| 3     | 5     | 2  |
| 4     | 3     | 2  |
| 5     | 7     | 3  |
| 6     | 101   | 4  |
| 7     | 18    | 4  |

Answer:

```txt
max(dp) = 4
```

---

# ✅ 1D DP Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int lengthOfLIS(vector<int>& nums) {

        int n = nums.size();

        vector<int> dp(n, 1);

        int maximumLength = 1;

        for (int index = 0;
             index < n;
             index++) {

            for (int prev = 0;
                 prev < index;
                 prev++) {

                if (nums[index] > nums[prev]) {

                    dp[index] = max(
                        dp[index],
                        dp[prev] + 1);
                }
            }

            maximumLength =
                max(maximumLength,
                    dp[index]);
        }

        return maximumLength;
    }
};
```

---

# ⏱️ Complexity

| Type  | Complexity |
| ----- | ---------- |
| Time  | O(N²)      |
| Space | O(N)       |

---

# 🚀 Best Solution — Binary Search

This is the optimal LIS algorithm.

---

# 🧠 Core Idea

Maintain an array:

```txt
tails[]
```

Where:

```txt
tails[i] =
smallest ending value of LIS length i+1
```

---

# 🔥 Important Insight

We do NOT store actual LIS.

We store the:

* best possible tail
* smallest ending number

because smaller tail gives more future extension possibilities.

---

# 🌳 Dry Run

Example:

```txt
nums = [10,9,2,5,3,7,101,18]
```

---

## Step 1

```txt
tails = [10]
```

---

## Step 2

```txt
9 replaces 10

tails = [9]
```

---

## Step 3

```txt
2 replaces 9

tails = [2]
```

---

## Step 4

```txt
5 extends sequence

tails = [2,5]
```

---

## Step 5

```txt
3 replaces 5

tails = [2,3]
```

---

## Step 6

```txt
7 extends

tails = [2,3,7]
```

---

## Step 7

```txt
101 extends

tails = [2,3,7,101]
```

---

## Step 8

```txt
18 replaces 101

tails = [2,3,7,18]
```

---

# ✅ Final Answer

```txt
Length of tails = 4
```

---

# 🔍 Why Binary Search?

We need:

* first element ≥ current number

So we use:

```cpp
lower_bound()
```

---

# ✅ Binary Search Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:
    int lengthOfLIS(vector<int>& nums) {

        vector<int> tails;

        for (int number : nums) {

            auto iterator =
                lower_bound(
                    tails.begin(),
                    tails.end(),
                    number);

            // Extend LIS
            if (iterator == tails.end()) {
                tails.push_back(number);
            }

            // Replace existing tail
            else {
                *iterator = number;
            }
        }

        return tails.size();
    }
};
```

---

# ⏱️ Complexity

| Type  | Complexity  |
| ----- | ----------- |
| Time  | O(n \log n) |
| Space | O(N)        |

---

# 🧠 Why Replacing Works

Example:

```txt
[2,5]
```

Now we get:

```txt
3
```

Replacing:

```txt
[2,3]
```

is better because:

* smaller ending value
* more chance to extend later

---

# 🔥 LIS Pattern Recognition

You should think about LIS when you see:

* increasing sequence
* subsequence
* choose or skip
* maximize length
* chain problems
* sorting-like sequence problems

---

# 🔥 Important Variants

| Problem                     | Idea              |
| --------------------------- | ----------------- |
| Longest Bitonic Subsequence | LIS + LDS         |
| Number of LIS               | Count ways        |
| Printing LIS                | Parent tracking   |
| Largest Divisible Subset    | LIS pattern       |
| Russian Doll Envelopes      | LIS after sorting |

---

# 🎯 Interview Tips

## 🔹 O(N²) DP

* easiest to derive
* easiest to explain
* interview friendly

---

## 🔹 O(N log N)

* optimized
* difficult to derive
* frequently asked in top companies

---

# 🧠 Key Takeaways

* LIS is a classic DP problem
* recursion explores take/skip
* memoization removes overlap
* tabulation converts recursion to loops
* 1D DP is simplest optimized DP
* binary search gives optimal solution
* LIS appears in many advanced DP problems

---

# 📚 References

* [Codecademy LIS Explanation](https://www.codecademy.com/article/longest-increasing-subsequence-lis-explained?utm_source=chatgpt.com)
* [Baeldung LIS DP Guide](https://www.baeldung.com/cs/longest-increasing-subsequence-dynamic-programming?utm_source=chatgpt.com)
* [Wikipedia LIS Overview](https://en.wikipedia.org/wiki/Longest_increasing_subsequence?utm_source=chatgpt.com)

[1]: https://www.codecademy.com/article/longest-increasing-subsequence-lis-explained?utm_source=chatgpt.com "Longest Increasing Subsequence (LIS) Explained | Codecademy"

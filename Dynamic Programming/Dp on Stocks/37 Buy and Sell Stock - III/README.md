# <img src="https://assets.leetcode.com/static_assets/public/icons/favicon-32x32.png" width="28"> [123. Best Time to Buy and Sell Stock III](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/description/)

## 🤔 Problem Statement

You are given an array `prices[]` where:

```text id="rw2g5k"
prices[i] = stock price on day i
```

You may complete:

```text id="x2xv2e"
at most TWO transactions
```

Rules:

* Buy before selling
* Cannot hold multiple stocks simultaneously
* Must sell before buying again

Return the maximum profit possible. ([LeetCode Wiki][1])

---

# 🔥 Difference Between Stock I, II and III

| Problem   | Transactions Allowed   |
| --------- | ---------------------- |
| Stock I   | Only 1 transaction     |
| Stock II  | Unlimited transactions |
| Stock III | At most 2 transactions |

---

# 📌 Example

```cpp
prices = [3,3,5,0,0,3,1,4]
```

Best transactions:

```text id="6ecy3o"
Buy at 0 → Sell at 3 = 3
Buy at 1 → Sell at 4 = 3
```

Total:

```text id="o6n4pj"
3 + 3 = 6
```

---

# 🧠 DP State Thinking

In Stock II we used:

```text id="6vt07r"
(index, buy)
```

But now:

```text id="xlb00r"
transactions are limited
```

So we must track:

```text id="w5b3im"
how many transactions are left
```

---

# 🎯 DP State Definition

```cpp
dp[index][buy][cap]
```

Where:

| State   | Meaning                |
| ------- | ---------------------- |
| `index` | current day            |
| `buy`   | can buy or not         |
| `cap`   | remaining transactions |

---

# 🔥 Meaning of `cap`

```text id="svuoq2"
cap = remaining sells allowed
```

Because:

```text id="yx9t9s"
one transaction completes only after SELL
```

This “buy/sell with remaining transaction count” formulation is the standard DP modeling for Stock III. ([LeetCode Wiki][1])

---

# 🌳 Recursive Thinking

---

# 📌 If We Can Buy

Choices:

---

## 1️⃣ Buy Stock

```text id="om5cq0"
-pay price
```

Move to:

```text id="jpjmqz"
buy = 0
```

Cap remains same.

---

## 2️⃣ Skip

Move to next day.

---

# Formula

```text id="xq2xma"
max(
   -prices[index] + dfs(index+1, 0, cap),
    dfs(index+1, 1, cap)
)
```

---

# 📌 If We Have Stock (Cannot Buy)

Choices:

---

## 1️⃣ Sell Stock

```text id="ex3z7v"
+earn money
```

Move to:

```text id="w1w1db"
buy = 1
```

Now:

```text id="wdh5j0"
transaction completed
```

So:

```text id="2pof9n"
cap decreases
```

---

## 2️⃣ Hold

Do nothing.

---

# Formula

```text id="yv4xzc"
max(
    prices[index] + dfs(index+1, 1, cap-1),
    dfs(index+1, 0, cap)
)
```

---

# 🚀 Recursive Code

```cpp
class Solution {
public:

    int dfs(int index,
            int buy,
            int cap,
            vector<int>& prices) {

        // No days left
        // OR no transactions left
        if(index == prices.size() || cap == 0) {
            return 0;
        }

        // Can buy
        if(buy) {

            int buyStock =
                -prices[index] +
                dfs(index + 1, 0, cap, prices);

            int skip =
                dfs(index + 1, 1, cap, prices);

            return max(buyStock, skip);
        }

        // Can sell
        int sellStock =
            prices[index] +
            dfs(index + 1, 1, cap - 1, prices);

        int hold =
            dfs(index + 1, 0, cap, prices);

        return max(sellStock, hold);
    }

    int maxProfit(vector<int>& prices) {
        return dfs(0, 1, 2, prices);
    }
};
```

---

# 🌳 Recursion Tree

Example:

```cpp
prices = [3,5]
```

---

```mermaid
graph TD

A["f(0,BUY,2)"]

A -->|"Buy -3"| B["f(1,SELL,2)"]
A -->|"Skip"| C["f(1,BUY,2)"]

B -->|"Sell +5"| D["f(2,BUY,1)=0"]
B -->|"Hold"| E["f(2,SELL,2)=0"]

C -->|"Buy -5"| F["f(2,SELL,2)=0"]
C -->|"Skip"| G["f(2,BUY,2)=0"]
```

---

# 🔥 Overlapping Subproblems

Notice:

```text id="2r6ij7"
same states repeat many times
```

Example:

```text id="8r7f8k"
f(index,buy,cap)
```

So recursion becomes exponential.

We optimize using:

```text id="18j9pd"
Memoization
```

---

# 🚀 Memoization

---

# 🧠 DP Table

```cpp
dp[index][buy][cap]
```

Dimensions:

| Dimension | Size |
| --------- | ---- |
| index     | n    |
| buy       | 2    |
| cap       | 3    |

Why `3`?

Because:

```text id="qlp0w6"
cap = 0,1,2
```

---

# ✅ Memoization Code

```cpp
class Solution {
public:

    int dfs(int index,
            int buy,
            int cap,
            vector<int>& prices,
            vector<vector<vector<int>>>& dp) {

        if(index == prices.size() || cap == 0) {
            return 0;
        }

        if(dp[index][buy][cap] != -1) {
            return dp[index][buy][cap];
        }

        // Can buy
        if(buy) {

            int buyStock =
                -prices[index] +
                dfs(index + 1, 0, cap,
                    prices, dp);

            int skip =
                dfs(index + 1, 1, cap,
                    prices, dp);

            return dp[index][buy][cap] =
                max(buyStock, skip);
        }

        // Can sell
        int sellStock =
            prices[index] +
            dfs(index + 1, 1, cap - 1,
                prices, dp);

        int hold =
            dfs(index + 1, 0, cap,
                prices, dp);

        return dp[index][buy][cap] =
            max(sellStock, hold);
    }

    int maxProfit(vector<int>& prices) {

        int n = prices.size();

        vector<vector<vector<int>>> dp(
            n,
            vector<vector<int>>(
                2,
                vector<int>(3, -1)
            )
        );

        return dfs(0, 1, 2, prices, dp);
    }
};
```

---

# 🚀 Tabulation

Since:

```text id="a5wn20"
current state depends on future state
```

we traverse:

```text id="tjlwm8"
backward
```

---

# 🧠 Transition Formula

---

# Buy State

```text id="jlwm7"
dp[index][1][cap]
=
max(
   -prices[index] + dp[index+1][0][cap],
    dp[index+1][1][cap]
)
```

---

# Sell State

```text id="jlwm6"
dp[index][0][cap]
=
max(
    prices[index] + dp[index+1][1][cap-1],
    dp[index+1][0][cap]
)
```

---

# ✅ Tabulation Code

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {

        int n = prices.size();

        vector<vector<vector<int>>> dp(
            n + 1,
            vector<vector<int>>(
                2,
                vector<int>(3, 0)
            )
        );

        for(int index = n - 1;
            index >= 0;
            index--) {

            for(int cap = 1;
                cap <= 2;
                cap++) {

                // Can buy
                dp[index][1][cap] = max(

                    -prices[index] +
                    dp[index + 1][0][cap],

                    dp[index + 1][1][cap]
                );

                // Can sell
                dp[index][0][cap] = max(

                    prices[index] +
                    dp[index + 1][1][cap - 1],

                    dp[index + 1][0][cap]
                );
            }
        }

        return dp[0][1][2];
    }
};
```

---

# 📊 DP Table Understanding

Example:

```cpp
prices = [3,5]
```

---

# Base Row

```text
dp[2][*][*] = 0
```

No days left.

---

# Index = 1

Price = `5`

| buy | cap | value |
| --- | --- | ----- |
| 1   | 1   | 0     |
| 0   | 1   | 5     |
| 1   | 2   | 0     |
| 0   | 2   | 5     |

---

# Index = 0

Price = `3`

| buy | cap | value |
| --- | --- | ----- |
| 1   | 1   | 2     |
| 0   | 1   | 5     |
| 1   | 2   | 2     |
| 0   | 2   | 5     |

Final answer:

```text id="jlwm5"
dp[0][1][2] = 2
```

---

# 🚀 Space Optimization

Observation:

```text id="jlwm4"
current row depends only on next row
```

So:

```text id="jlwm3"
3D DP → 2D DP
```

---

# ✅ Space Optimized Code

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {

        vector<vector<int>> ahead(
            2, vector<int>(3, 0));

        vector<vector<int>> curr(
            2, vector<int>(3, 0));

        for(int index = prices.size() - 1;
            index >= 0;
            index--) {

            for(int cap = 1;
                cap <= 2;
                cap++) {

                // Buy
                curr[1][cap] = max(

                    -prices[index] +
                    ahead[0][cap],

                    ahead[1][cap]
                );

                // Sell
                curr[0][cap] = max(

                    prices[index] +
                    ahead[1][cap - 1],

                    ahead[0][cap]
                );
            }

            ahead = curr;
        }

        return ahead[1][2];
    }
};
```

---

# 🚀 Most Optimized 4-Variable Solution

Instead of DP table,
we track only 4 states.

---

# 🧠 State Meaning

| Variable | Meaning                  |
| -------- | ------------------------ |
| `buy1`   | profit after first buy   |
| `sell1`  | profit after first sell  |
| `buy2`   | profit after second buy  |
| `sell2`  | profit after second sell |

This 4-variable optimization is the classic O(1)-space solution for Stock III. ([LeetCode Wiki][1])

---

# 🔥 Transition

```text id="jlwm2"
buy1  = max(buy1, -price)

sell1 = max(sell1, buy1 + price)

buy2  = max(buy2, sell1 - price)

sell2 = max(sell2, buy2 + price)
```

---

# ✅ Optimized Code

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {

        int buy1 = INT_MIN;
        int sell1 = 0;

        int buy2 = INT_MIN;
        int sell2 = 0;

        for(int price : prices) {

            buy1 =
                max(buy1, -price);

            sell1 =
                max(sell1,
                    buy1 + price);

            buy2 =
                max(buy2,
                    sell1 - price);

            sell2 =
                max(sell2,
                    buy2 + price);
        }

        return sell2;
    }
};
```

---

# 📊 State Flow Visualization

```text
Buy First Stock
      ↓
Sell First Stock
      ↓
Buy Second Stock
      ↓
Sell Second Stock
```

---

# 🔥 Why `cap` Decreases on Sell?

Because:

```text id="jlwm1"
transaction completes only after selling
```

Example:

```text
Buy stock → transaction not completed yet
Sell stock → transaction completed
```

This transaction-counting convention is standard in stock DP problems. ([LeetCode Wiki][1])

---

# ⏱️ Complexity Analysis

| Approach        | Time        | Space      |
| --------------- | ----------- | ---------- |
| Recursion       | Exponential | O(N) stack |
| Memoization     | O(N×2×3)    | O(N×2×3)   |
| Tabulation      | O(N×2×3)    | O(N×2×3)   |
| Space Optimized | O(N×2×3)    | O(2×3)     |
| 4 Variables     | O(N)        | O(1)       |

---

# 🎯 Interview Insight

Stock DP pattern usually evolves like:

| Problem   | Extra State     |
| --------- | --------------- |
| Stock I   | no extra state  |
| Stock II  | buy/sell        |
| Stock III | transaction cap |
| Stock IV  | k transactions  |
| Cooldown  | cooldown state  |
| Fee       | transaction fee |

Understanding:

```text id="jlwm0"
(index, buy, cap)
```

is the key foundation for all advanced stock DP problems. ([AlgoMonster][2])

---

# 🎥 Video Tutorials

[Leetcode 123. Best Time to Buy and Sell Stock III [ Algorithm + Code Explained]](https://www.youtube.com/watch?v=gVavspgEHyM&utm_source=chatgpt.com)

[LeetCode 123 | Best Time to Buy and Sell Stock III | Solution Explained](https://www.youtube.com/watch?v=B3t3QioYKmo&utm_source=chatgpt.com)

[1]: https://leetcode.doocs.org/en/lc/123/?utm_source=chatgpt.com "123. Best Time to Buy and Sell Stock III - LeetCode Wiki"
[2]: https://algo.monster/liteproblems/123?utm_source=chatgpt.com "123. Best Time to Buy and Sell Stock III - In-Depth Explanation"

# <img src="https://assets.leetcode.com/static_assets/public/icons/favicon-32x32.png" width="28"> [122. Best Time to Buy and Sell Stock II](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/description/)

## 🤔 Problem Statement

You are given an array `prices[]` where:

```text
prices[i] = stock price on day i
```

You may:

* Buy and sell the stock multiple times
* Hold only one stock at a time
* Sell before buying again

Return the **maximum profit** possible. ([LeetCode Fandom][1])

---

# 🔥 Difference Between Stock I and Stock II

| Problem  | Transactions Allowed    |
| -------- | ----------------------- |
| Stock I  | Only one buy + one sell |
| Stock II | Unlimited transactions  |

Example:

```cpp
prices = [1,3,2,10]
```

## Stock I

```text
Buy at 1
Sell at 10

Profit = 9
```

## Stock II

```text
Buy at 1 → Sell at 3 = 2
Buy at 2 → Sell at 10 = 8

Total Profit = 10
```

This exact confusion is commonly discussed by learners solving Stock I vs Stock II. ([Reddit][2])

---

# 🧠 DP State Thinking

At every index:

We have 2 choices:

---

## State 1 → Can Buy

Meaning:

```text
Currently we do NOT own a stock
```

Choices:

* Buy stock
* Skip

---

## State 2 → Cannot Buy

Meaning:

```text
We already own a stock
```

Choices:

* Sell stock
* Skip

---

# 🎯 DP State Definition

```cpp
dp[index][buy]
```

Where:

| State     | Meaning                 |
| --------- | ----------------------- |
| `index`   | current day             |
| `buy = 1` | allowed to buy          |
| `buy = 0` | currently holding stock |

---

# 🌳 Recursion Solution

---

## 🧠 Recursive Transition

---

### If We Can Buy

We have 2 choices:

---

## 1️⃣ Buy Stock

```text
-profit because money spent
```

Move to:

```text
buy = 0
```

---

## 2️⃣ Skip

Move to next day.

---

### Formula

```text
max(
   -prices[index] + dfs(index+1, 0),
    dfs(index+1, 1)
)
```

---

# 📌 If We Have Stock (Cannot Buy)

We also have 2 choices:

---

## 1️⃣ Sell Stock

```text
+profit because money earned
```

Move to:

```text
buy = 1
```

---

## 2️⃣ Skip

Keep holding stock.

---

### Formula

```text
max(
    prices[index] + dfs(index+1, 1),
    dfs(index+1, 0)
)
```

---

# ✅ Recursive Code

```cpp
class Solution {
public:

    int dfs(int index, int buy,
            vector<int>& prices) {

        // No days left
        if(index == prices.size()) {
            return 0;
        }

        // Can buy
        if(buy) {

            int buyStock =
                -prices[index] +
                dfs(index + 1, 0, prices);

            int skip =
                dfs(index + 1, 1, prices);

            return max(buyStock, skip);
        }

        // Can sell
        int sellStock =
            prices[index] +
            dfs(index + 1, 1, prices);

        int skip =
            dfs(index + 1, 0, prices);

        return max(sellStock, skip);
    }

    int maxProfit(vector<int>& prices) {
        return dfs(0, 1, prices);
    }
};
```

---

# 🌳 Recursion Tree

Example:

```cpp
prices = [1,2,3]
```

---

```mermaid
graph TD

A["dfs(0, BUY)"]

A -->|"Buy -1"| B["dfs(1, SELL)"]
A -->|"Skip"| C["dfs(1, BUY)"]

%% SELL SIDE
B -->|"Sell +2"| D["dfs(2, BUY)"]
B -->|"Hold"| E["dfs(2, SELL)"]

%% BUY SIDE
C -->|"Buy -2"| F["dfs(2, SELL)"]
C -->|"Skip"| G["dfs(2, BUY)"]

%% CONTINUE
D -->|"Buy -3"| H["dfs(3, SELL)=0"]
D -->|"Skip"| I["dfs(3, BUY)=0"]

E -->|"Sell +3"| J["dfs(3, BUY)=0"]
E -->|"Hold"| K["dfs(3, SELL)=0"]

F -->|"Sell +3"| L["dfs(3, BUY)=0"]
F -->|"Hold"| M["dfs(3, SELL)=0"]

G -->|"Buy -3"| N["dfs(3, SELL)=0"]
G -->|"Skip"| O["dfs(3, BUY)=0"]
```

---

# 🔥 Important Insight

Notice:

```text
Same states repeat again and again
```

Example:

```text
dfs(2, BUY)
dfs(2, SELL)
```

This creates:

```text
Overlapping Subproblems
```

So we use:

```text
DP Memoization
```

---

# 🚀 Memoization Solution

## 🧠 DP Table

```cpp
dp[index][buy]
```

| buy | Meaning  |
| --- | -------- |
| 1   | Can Buy  |
| 0   | Can Sell |

---

## ✅ Memoization Code

```cpp
class Solution {
public:

    int dfs(int index, int buy,
            vector<int>& prices,
            vector<vector<int>>& dp) {

        if(index == prices.size()) {
            return 0;
        }

        if(dp[index][buy] != -1) {
            return dp[index][buy];
        }

        // Can buy
        if(buy) {

            int buyStock =
                -prices[index] +
                dfs(index + 1, 0, prices, dp);

            int skip =
                dfs(index + 1, 1, prices, dp);

            return dp[index][buy] =
                max(buyStock, skip);
        }

        // Can sell
        int sellStock =
            prices[index] +
            dfs(index + 1, 1, prices, dp);

        int skip =
            dfs(index + 1, 0, prices, dp);

        return dp[index][buy] =
            max(sellStock, skip);
    }

    int maxProfit(vector<int>& prices) {

        int n = prices.size();

        vector<vector<int>> dp(
            n, vector<int>(2, -1));

        return dfs(0, 1, prices, dp);
    }
};
```

---

# 📊 DP Table Visualization

Example:

```cpp
prices = [7,1,5,3]
```

---

## Meaning

```text
dp[i][1] = max profit if we can buy
dp[i][0] = max profit if we own stock
```

---

# 🧾 Tabulation

We fill from back:

```text
index = n-1 → 0
```

---

# ✅ DP Table

| Index | Price | dp[i][1] (Buy) | dp[i][0] (Sell) |
| ----- | ----- | -------------- | --------------- |
| 4     | Base  | 0              | 0               |
| 3     | 3     | 0              | 3               |
| 2     | 5     | 0              | 5               |
| 1     | 1     | 4              | 5               |
| 0     | 7     | 4              | 11              |

---

# 🧠 Transition Formula

## Buy State

```text
dp[i][1] =
max(
   -prices[i] + dp[i+1][0],
    dp[i+1][1]
)
```

---

## Sell State

```text
dp[i][0] =
max(
    prices[i] + dp[i+1][1],
    dp[i+1][0]
)
```

---

# ✅ Tabulation Code

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {

        int n = prices.size();

        vector<vector<int>> dp(
            n + 1, vector<int>(2, 0));

        for(int index = n - 1;
            index >= 0;
            index--) {

            // Can buy
            dp[index][1] = max(
                -prices[index] +
                dp[index + 1][0],

                dp[index + 1][1]
            );

            // Can sell
            dp[index][0] = max(
                prices[index] +
                dp[index + 1][1],

                dp[index + 1][0]
            );
        }

        return dp[0][1];
    }
};
```

---

# 🚀 Space Optimization

Observation:

```text
Current row depends only on next row
```

So we only need:

* next row
* current row

---

# ✅ Space Optimized Code

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {

        vector<int> next(2, 0);
        vector<int> curr(2, 0);

        for(int index = prices.size() - 1;
            index >= 0;
            index--) {

            // Buy state
            curr[1] = max(
                -prices[index] + next[0],
                next[1]
            );

            // Sell state
            curr[0] = max(
                prices[index] + next[1],
                next[0]
            );

            next = curr;
        }

        return next[1];
    }
};
```

---

# ⚡ Greedy Optimization

This problem also has a greedy observation:

Whenever:

```text
prices[i] > prices[i-1]
```

Take the profit.

Because:

```text
every upward slope contributes profit
```

This is the simplest optimal solution for Stock II. ([Educative][3])

---

# ✅ Greedy Code

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {

        int profit = 0;

        for(int i = 1;
            i < prices.size();
            i++) {

            if(prices[i] > prices[i - 1]) {

                profit +=
                    prices[i] - prices[i - 1];
            }
        }

        return profit;
    }
};
```

---

# 🧠 Why Greedy Works?

Example:

```cpp
prices = [1,2,3,4]
```

Greedy takes:

```text
(2-1) + (3-2) + (4-3)
= 3
```

Which equals:

```text
4 - 1 = 3
```

So capturing every increasing slope gives total maximum profit.

---

# ⏱️ Complexity Analysis

| Approach        | Time        | Space      |
| --------------- | ----------- | ---------- |
| Recursion       | Exponential | O(N) stack |
| Memoization     | O(N×2)      | O(N×2)     |
| Tabulation      | O(N×2)      | O(N×2)     |
| Space Optimized | O(N×2)      | O(2)       |
| Greedy          | O(N)        | O(1)       |

---

# 🎯 Important Interview Insight

Stock DP problems usually use:

```text
(index, buy/sell)
```

state pattern.

Future stock problems add:

* transaction limit
* cooldown
* transaction fee

This exact state transition idea extends to those variants too.

---

# 🎥 Video Tutorials

[![Best Time to Buy and Sell Stock II Explanation](https://img.youtube.com/vi/nGJmxkUJQGs/maxresdefault.jpg)](https://youtu.be/nGJmxkUJQGs?list=PLgUwDviBIf0qUlt5H_kiKYaNSqJ81PMMY)

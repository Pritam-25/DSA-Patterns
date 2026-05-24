# 🧠 Dynamic Programming — Complete Pattern Recognition CheatSheet

This is the **one-stop DP revision notebook** for:

* recognizing DP patterns
* identifying states
* writing recurrence
* choosing loops
* understanding transitions
* interview revision

The patterns shown in your image are the **most repeated parent patterns** in interview DP.

# 🌳 Master DP Pattern Tree

```text id="5nd7q4"
Dynamic Programming
│
├── Fibonacci Pattern
├── 0/1 Knapsack Pattern
├── Unbounded Knapsack Pattern
├── LCS Pattern
├── LIS Pattern
├── Kadane Pattern
├── DP on Grids
├── Matrix Chain Multiplication
└── DP on Trees
```

# 🧩 HOW TO IDENTIFY DP

# ✅ DP Exists When

## 1️⃣ Choices Exist

```text id="r7x8ks"
take / not take
left / right
buy / sell
cut / not cut
```

## 2️⃣ Overlapping Subproblems

Same states repeat.

## 3️⃣ Optimization / Counting

Questions ask:

```text id="wdhnfz"
minimum
maximum
count ways
possible?
```

# 🔥 UNIVERSAL DP TEMPLATE

## Memoization

```cpp id="i7nrf7"
int dfs(state) {

    if (base case) {
        return answer;
    }

    if (dp[state] != -1) {
        return dp[state];
    }

    int answer = transition;

    return dp[state] = answer;
}
```

# 🧠 GOLDEN DP QUESTIONS

Always ask:

| Question                | Meaning     |
| ----------------------- | ----------- |
| What changes?           | DP state    |
| What choices exist?     | transitions |
| What repeats?           | memoization |
| What is smallest state? | base case   |

# 1️⃣ Fibonacci Pattern

# 🧠 Recognition

If problem says:

```text id="lddbwe"
1 step or 2 step
ways
count paths
simple recurrence
```

Think:

```text id="sqn8dx"
FIBONACCI DP
```

# 📌 Famous Problems

* Fibonacci
* Climbing Stairs
* Frog Jump
* Min Cost Climbing Stairs

# 🧠 State

```cpp id="rr3xdh"
dp[i]
```

Meaning:

```text id="rythpv"
answer till index i
```

# 🔥 Transition

Usually:

```text id="f5e4vs"
dp[i] depends on previous states
```

# 📦 Structure

```cpp id="9o0h7l"
dp[i] = dp[i - 1] + dp[i - 2];
```

# 🧠 Visualization

```text id="l9kz8j"
f(n)
├── f(n-1)
└── f(n-2)
```

# 🎯 Key Trick

Only previous few states matter.

Usually space optimization possible.

# 2️⃣ 0/1 Knapsack Pattern

# 🧠 Recognition

If question says:

```text id="s2l3r4"
take or not take
pick once
subset
partition
target
```

Think:

```text id="1v4p0x"
0/1 KNAPSACK
```

# 📌 Famous Problems

* Subset Sum
* Partition Equal Subset
* Target Sum
* Count Subsets
* 0/1 Knapsack

# 🧠 State

```cpp id="db3gzd"
dp[index][target]
```

Meaning:

```text id="x0lc7w"
answer using index onward
with remaining target
```

# 🔥 Transition

```text id="es4c8y"
Take
Not Take
```

# 📦 Structure

```cpp id="9wsx4r"
take = dfs(index + 1, target - arr[index]);

notTake = dfs(index + 1, target);

return take || notTake;
```

# 🌳 Visual Tree

```text id="p9u1bw"
index
├── take
└── not take
```

# 🎯 Key Insight

Element usable:

```text id="qqi7dg"
ONLY ONCE
```

# 3️⃣ Unbounded Knapsack Pattern

# 🧠 Recognition

If question says:

```text id="xw9q5m"
infinite supply
reuse allowed
multiple times
rod cutting
coin change
```

Think:

```text id="d1nd2x"
UNBOUNDED KNAPSACK
```

# 📌 Famous Problems

* Coin Change
* Coin Change II
* Rod Cutting
* Integer Break

# 🧠 Difference from 0/1

## 0/1

```cpp id="bjlwmk"
index + 1
```

## Unbounded

```cpp id="gk8h3f"
same index again
```

because reuse allowed.

# 📦 Structure

```cpp id="i3y4pj"
take = dfs(index, target - arr[index]);

notTake = dfs(index + 1, target);
```

# 🎯 Key Trick

If reuse allowed:

```text id="7f3pq9"
stay at same index
```

# 4️⃣ LCS Pattern

# 🧠 Recognition

If question says:

```text id="zlwkgi"
two strings
subsequence
matching
palindrome
edit
convert
```

Think:

```text id="tlp0sl"
LCS PATTERN
```

# 📌 Famous Problems

* LCS
* Longest Palindromic Subsequence
* Edit Distance
* Distinct Subsequences
* Shortest Common Supersequence

# 🧠 State

```cpp id="y3pl1k"
dp[i][j]
```

Meaning:

```text id="gnf92x"
answer using suffixes
from i and j
```

# 🔥 Transition

## Match

```cpp id="7p3bsv"
1 + dfs(i + 1, j + 1)
```

## Not Match

```cpp id="l6f0gc"
max(
    dfs(i + 1, j),
    dfs(i, j + 1)
)
```

# 🎯 Golden Insight

Whenever TWO STRINGS appear:

Think LCS first.

# 5️⃣ LIS Pattern

# 🧠 Recognition

If question says:

```text id="l2q1op"
increasing
decreasing
sequence
chain
subset ordering
```

Think:

```text id="3d5g0n"
LIS PATTERN
```

# 📌 Famous Problems

* LIS
* Longest Bitonic
* Largest Divisible Subset
* Russian Doll Envelopes

# 🧠 State

Usually:

```cpp id="bwsjlwm"
dp[index]
```

or

```cpp id="cw2l1p"
dp[index][prev]
```

# 🔥 Transition

```text id="c5l0xe"
take current if valid
```

# 📦 Structure

```cpp id="i1bjlwm"
if (arr[index] > arr[prev]) {
    take = 1 + dfs(index + 1, index);
}
```

# 🎯 Key Insight

Previous element matters.

# 6️⃣ Kadane Pattern

# 🧠 Recognition

If question says:

```text id="v7q1lx"
maximum subarray
contiguous
maximum sum
```

Think:

```text id="v9m1ru"
KADANE
```

# 📌 Famous Problems

* Maximum Subarray
* Maximum Product Subarray
* Circular Subarray Sum

# 🧠 State

Usually:

```text id="ihuv9m"
current running answer
```

# 📦 Structure

```cpp id="a5t9wq"
currentSum = max(
    arr[i],
    currentSum + arr[i]
);
```

# 🎯 Key Insight

Either:

* extend subarray
* start fresh

# 7️⃣ DP on Grids

# 🧠 Recognition

If question says:

```text id="yr3f0g"
matrix
grid
paths
top-left
bottom-right
```

Think:

```text id="gq7m2b"
GRID DP
```

# 📌 Famous Problems

* Unique Paths
* Min Path Sum
* Cherry Pickup
* Falling Path Sum

# 🧠 State

```cpp id="qtjlwm"
dp[row][col]
```

# 🔥 Transition

Usually:

```text id="z3v0mi"
up
left
down
right
diagonal
```

# 📦 Structure

```cpp id="c6t4zy"
dp[r][c] =
    min(dp[r-1][c], dp[r][c-1]);
```

# 🎯 Key Insight

Grid movement creates recurrence.

# 8️⃣ Matrix Chain Multiplication (Partition DP)

# 🧠 Recognition

If question says:

```text id="z5w8fs"
partition
cut
burst
split
parenthesize
```

Think:

```text id="w3g9lk"
PARTITION DP
```

# 📌 Famous Problems

* MCM
* Burst Balloons
* Palindrome Partitioning
* Minimum Cost to Cut Stick

# 🧠 State

```cpp id="m5y8ut"
dp[i][j]
```

Meaning:

```text id="l7o3re"
answer for range i to j
```

# 🔥 Transition

Try all partitions:

```cpp id="c3t7wa"
for (int k = i; k < j; k++)
```

# 📦 Structure

```cpp id="m1u7yb"
answer = min(
    left +
    right +
    partitionCost
);
```

# 🎯 Key Insight

Try every possible cut.

# 9️⃣ DP on Trees

# 🧠 Recognition

If question says:

```text id="t8w5yl"
binary tree
rob nodes
diameter
independent set
```

Think:

```text id="f7o0nv"
TREE DP
```

# 📌 Famous Problems

* House Robber III
* Diameter of Tree
* Binary Tree Cameras

# 🧠 State

Usually:

```text id="v0p9yt"
answer from subtree
```

# 📦 Structure

```cpp id="h4z1lm"
left = dfs(root->left);
right = dfs(root->right);
```

Combine children answers.

# 🎯 Key Insight

Each subtree becomes DP state.

# 🔥 SUPER IMPORTANT PATTERN MAP

| Pattern      | Recognition Word    |
| ------------ | ------------------- |
| Fibonacci    | ways / steps        |
| 0/1 Knapsack | take/not take       |
| Unbounded    | infinite supply     |
| LCS          | two strings         |
| LIS          | increasing sequence |
| Kadane       | contiguous maximum  |
| Grid DP      | matrix paths        |
| Partition DP | cut/split           |
| Tree DP      | subtree answers     |

# 🧠 FAST INTERVIEW IDENTIFICATION

# If Question Says...

| Clue            | Pattern      |
| --------------- | ------------ |
| subset / target | 0/1 Knapsack |
| reuse allowed   | Unbounded    |
| two strings     | LCS          |
| increasing      | LIS          |
| contiguous      | Kadane       |
| grid            | Grid DP      |
| partition       | MCM          |
| subtree         | Tree DP      |

# 🌟 FINAL DP SOLVING FLOW

```text id="dbgv02"
Recursion
   ↓
Memoization
   ↓
Tabulation
   ↓
Space Optimization
```

# 🚀 Ultimate DP Interview Strategy

## Step 1

Write recursion first.

## Step 2

Identify changing variables.

Those become DP dimensions.

## Step 3

Memoize.

## Step 4

Convert to tabulation.

# 🏆 GOLDEN RULE

```text id="g8m4dw"
DP is just recursion +
caching repeated states.
```

That single line explains almost all DP.

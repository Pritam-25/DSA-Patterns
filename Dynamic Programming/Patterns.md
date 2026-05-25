# 🧠 Dynamic Programming — Complete Pattern Recognition CheatSheet

This is the **one-stop DP revision notebook** for:

- recognizing DP patterns
- identifying states
- writing recurrence
- choosing loops
- understanding transitions
- interview revision

The patterns shown in your image are the **most repeated parent patterns** in interview DP.

## 🌳 Master DP Pattern Tree

```text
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

## 🧩 HOW TO IDENTIFY DP

### ✅ DP Exists When

#### 1️⃣ Choices Exist

```text
take / not take
left / right
buy / sell
cut / not cut
```

#### 2️⃣ Overlapping Subproblems

Same states repeat.

#### 3️⃣ Optimization / Counting

Questions ask:

```text
minimum
maximum
count ways
possible?
```

## 🔥 UNIVERSAL DP TEMPLATE

### Memoization

```cpp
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

## 🧠 GOLDEN DP QUESTIONS

Always ask:

| Question                | Meaning     |
| ----------------------- | ----------- |
| What changes?           | DP state    |
| What choices exist?     | transitions |
| What repeats?           | memoization |
| What is smallest state? | base case   |

## 1️⃣ Fibonacci Pattern

### 🧠 Recognition

If problem says:

```text
1 step or 2 step
ways
count paths
simple recurrence
```

Think:

```text
FIBONACCI DP
```

### 📌 Famous Problems

- Fibonacci
- Climbing Stairs
- Frog Jump
- Min Cost Climbing Stairs

### 🧠 State

```cpp
dp[i]
```

Meaning:

```text
answer till index i
```

### 🔥 Transition

Usually:

```text
dp[i] depends on previous states
```

### 📦 Structure

```cpp
dp[i] = dp[i - 1] + dp[i - 2];
```

### 🌳 Visualization

```text
f(n)
├── f(n-1)
└── f(n-2)
```

### 🎯 Key Trick

Only previous few states matter. Usually space optimization possible.

## 2️⃣ 0/1 Knapsack Pattern

### 🧠 Recognition

If question says:

```text
take or not take
pick once
subset
partition
target
```

Think:

```text
0/1 KNAPSACK
```

### 📌 Famous Problems

- Subset Sum
- Partition Equal Subset
- Target Sum
- Count Subsets
- 0/1 Knapsack

### 🧠 State

```cpp
dp[index][target]
```

Meaning:

```text
answer using index onward
with remaining target
```

### 🔥 Transition

```text
Take
Not Take
```

### 📦 Structure

```cpp
take = dfs(index + 1, target - arr[index]);

notTake = dfs(index + 1, target);

return take || notTake;
```

### 🌳 Visual Tree

```text
index
├── take
└── not take
```

### 🎯 Key Insight

Element usable: `ONLY ONCE`

## 3️⃣ Unbounded Knapsack Pattern

### 🧠 Recognition

If question says:

```text
infinite supply
reuse allowed
multiple times
rod cutting
coin change
```

Think:

```text
UNBOUNDED KNAPSACK
```

### 📌 Famous Problems

- Coin Change
- Coin Change II
- Rod Cutting
- Integer Break

### 🧠 Difference from 0/1

#### 0/1

```cpp
index + 1
```

#### Unbounded

```cpp
same index again
```

Because reuse allowed.

### 📦 Structure

```cpp
take = dfs(index, target - arr[index]);

notTake = dfs(index + 1, target);
```

### 🎯 Key Trick

If reuse allowed: stay at same index.

## 4️⃣ LCS Pattern

### 🧠 Recognition

If question says:

```text
two strings
subsequence
matching
palindrome
edit
convert
```

Think:

```text
LCS PATTERN
```

### 📌 Famous Problems

- LCS
- Longest Palindromic Subsequence
- Edit Distance
- Distinct Subsequences
- Shortest Common Supersequence

### 🧠 State

```cpp
dp[i][j]
```

Meaning:

```text
answer using suffixes
from i and j
```

### 🔥 Transition

#### Match

```cpp
1 + dfs(i + 1, j + 1)
```

#### Not Match

```cpp
max(
    dfs(i + 1, j),
    dfs(i, j + 1)
)
```

### 🎯 Golden Insight

Whenever TWO STRINGS appear: Think LCS first.

## 5️⃣ LIS Pattern

### 🧠 Recognition

If question says:

```text
increasing
decreasing
sequence
chain
subset ordering
```

Think:

```text
LIS PATTERN
```

### 📌 Famous Problems

- LIS
- Longest Bitonic
- Largest Divisible Subset
- Russian Doll Envelopes

### 🧠 State

Usually:

```cpp
dp[index]
```

or

```cpp
dp[index][prev]
```

### 🔥 Transition

```cpp
if (arr[index] > arr[prev]) {
    take = 1 + dfs(index + 1, index);
}
```

### 🎯 Key Insight

Previous element matters.

## 6️⃣ Kadane Pattern

### 🧠 Recognition

If question says:

```text
maximum subarray
contiguous
maximum sum
```

Think:

```text
KADANE
```

### 📌 Famous Problems

- Maximum Subarray
- Maximum Product Subarray
- Circular Subarray Sum

### 🧠 State

Usually:

```text
current running answer
```

### 📦 Structure

```cpp
currentSum = max(
    arr[i],
    currentSum + arr[i]
);
```

### 🎯 Key Insight

Either extend subarray or start fresh.

## 7️⃣ DP on Grids

### 🧠 Recognition

If question says:

```text
matrix
grid
paths
top-left
bottom-right
```

Think:

```text
GRID DP
```

### 📌 Famous Problems

- Unique Paths
- Min Path Sum
- Cherry Pickup
- Falling Path Sum

### 🧠 State

```cpp
dp[row][col]
```

### 🔥 Transition

Usually:

```text
up
left
down
right
diagonal
```

### 📦 Structure

```cpp
dp[r][c] =
    min(dp[r-1][c], dp[r][c-1]);
```

### 🎯 Key Insight

Grid movement creates recurrence.

## 8️⃣ Matrix Chain Multiplication (Partition DP)

### 🧠 Recognition

If question says:

```text
partition
cut
burst
split
parenthesize
```

Think:

```text
PARTITION DP
```

### 📌 Famous Problems

- MCM
- Burst Balloons
- Palindrome Partitioning
- Minimum Cost to Cut Stick

### 🧠 State

```cpp
dp[i][j]
```

Meaning:

```text
answer for range i to j
```

### 🔥 Transition

Try all partitions:

```cpp
for (int k = i; k < j; k++)
```

### 📦 Structure

```cpp
answer = min(
    left +
    right +
    partitionCost
);
```

### 🎯 Key Insight

Try every possible cut.

## 9️⃣ DP on Trees

### 🧠 Recognition

If question says:

```text
binary tree
rob nodes
diameter
independent set
```

Think:

```text
TREE DP
```

### 📌 Famous Problems

- House Robber III
- Diameter of Tree
- Binary Tree Cameras

### 🧠 State

Usually:

```text
answer from subtree
```

### 📦 Structure

```cpp
left = dfs(root->left);
right = dfs(root->right);
```

Combine children answers.

### 🎯 Key Insight

Each subtree becomes DP state.

## 🔥 SUPER IMPORTANT PATTERN MAP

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

## 🧠 FAST INTERVIEW IDENTIFICATION

### If Question Says...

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

## 🌟 FINAL DP SOLVING FLOW

```text
Recursion
   ↓
Memoization
   ↓
Tabulation
   ↓
Space Optimization
```

## 🚀 Ultimate DP Interview Strategy

### Step 1

Write recursion first.

### Step 2

Identify changing variables.

Those become DP dimensions.

### Step 3

Memoize.

### Step 4

Convert to tabulation.

## 🏆 GOLDEN RULE

```text
DP is just recursion +
caching repeated states.
```

That single line explains almost all DP.

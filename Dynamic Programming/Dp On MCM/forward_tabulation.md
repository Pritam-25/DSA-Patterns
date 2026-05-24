# 🌳 Matrix Chain Multiplication — Forward Tabulation Notes

## 🧠 Core Idea

In Matrix Chain Multiplication (MCM):

```cpp id="95qzj0"
dp[i][j]
```

means:

```text id="xxlh1w"
Minimum multiplication cost
to multiply matrices from i → j
```

## 🔥 Recursion Relation

Recursive state:

```cpp id="xoq6lq"
dfs(i,j)
```

Transition:

```cpp id="pk0wlv"
dfs(i,j) = min over all k:

dfs(i,k) + dfs(k+1,j) + arr[i-1] * arr[k] * arr[j]
```

where:

```cpp id="2bm0is"
k ∈ [i, j-1]
```

## 🧠 Understanding the Dependency

Suppose we want:

```cpp id="f0yzvh"
dp[1][4]
```

It depends on:

```text id="n25xlj"
dp[1][1] + dp[2][4]
dp[1][2] + dp[3][4]
dp[1][3] + dp[4][4]
```

Notice:

| Current State | Depends On        |
| ------------- | ----------------- |
| dp[1][4]      | smaller intervals |
| dp[1][3]      | smaller intervals |
| dp[2][4]      | smaller intervals |

## ⚡ Key Observation

Every dependency is a:

```text id="rrqg4n"
SMALLER INTERVAL
```

So the natural strategy becomes:

```text id="b0t1ok"
Solve smaller intervals first
Then solve bigger intervals
```

# 📐 Interval Geometry Thinking

Instead of thinking:

```text id="9nq1p0"
Which i comes first?
```

Forward interval DP thinks:

```text id="zckg8q"
Which interval length comes first?
```

## ✅ Fill Order

First solve:

```text id="n1a5cn"
length = 1
```

Then:

```text id="e1l8jk"
length = 2
```

Then:

```text id="v4bpf5"
length = 3
```

Then:

```text id="jq5hh9"
length = 4
```

![alt text](image-3.png)

```mermaid
graph LR

A["Length = 1<br>dp[i][i]=0"]

A --> B["Length = 2"]

B --> C["dp[1][2]=6000"]

B --> D["dp[2][3]=24000"]

C --> E["Length = 3"]

D --> E

E --> F["dp[1][3]"]

F --> G["k=1 → 32000"]

F --> H["k=2 → 18000"]

G --> I["min = 18000"]

H --> I
```

# 🌳 Forward DP Traversal Order

## For:

```cpp id="0qdzax"
arr = [40,20,30,10,30]
```

DP filling order becomes:

## Length = 2

```text id="qlyww9"
dp[1][2]
dp[2][3]
dp[3][4]
```

## Length = 3

```text id="1zc6xw"
dp[1][3]
dp[2][4]
```

## Length = 4

```text id="m5u4zi"
dp[1][4]
```

# 💻 Forward Tabulation Code

```cpp id="gw5r2t"
class Solution {
   public:
    int matrixChainMultiplication(vector<int>& arr) {
        int n = arr.size();

        vector<vector<int>> dp(n, vector<int>(n, 0));

        // length of interval
        for (int len = 2; len < n; len++) {
            // starting index
            for (int i = 1; i + len - 1 < n; i++) {
                int j = i + len - 1;

                dp[i][j] = INT_MAX;

                // partition point
                for (int k = i; k < j; k++) {
                    int leftCost = dp[i][k];
                    int rightCost = dp[k + 1][j];

                    int mergeCost = arr[i - 1] * arr[k] * arr[j];

                    int totalCost = leftCost + rightCost + mergeCost;

                    dp[i][j] = min(dp[i][j], totalCost);
                }
            }
        }

        return dp[1][n - 1];
    }
};
```

# 🔁 Loop Meaning

## 1️⃣ Length Loop

```cpp id="l2g2u9"
for (int len = 2; len < n; len++)
```

Means:

```text id="wv51g0"
Solve small intervals first
Then bigger intervals
```

## 2️⃣ Start Index

```cpp id="nsm8ty"
for (int i = 1; i + len - 1 < n; i++)
```

Chooses interval start.

## 3️⃣ End Index

```cpp id="f4xxrt"
int j = i + len - 1;
```

Builds interval:

```text id="lczqpr"
[i ... j]
```

## 4️⃣ Partition Loop

```cpp id="4g4s2s"
for (int k = i; k < j; k++)
```

Tries every split point.

# 🔥 Why Forward DP Works

Because before solving:

```cpp id="yzx95z"
dp[i][j]
```

all smaller intervals are already computed.

That guarantees:

```cpp id="9h9vbe"
dp[i][k]
dp[k+1][j]
```

already exist.

# ⚡ Forward vs Backward DP

## Forward DP

Thinking style:

```text id="k7ctio"
Grow interval size
```

Traversal:

```cpp id="r54n7n"
length = 2 → n
```

More geometric / table-oriented.

## Backward DP

Thinking style:

```text id="fdhvlc"
Follow recursion dependencies
```

Traversal:

```cpp id="fyjlwm"
i = n-1 → 1
```

More recursion-oriented.

# 🧠 Final Insight

Both approaches compute the SAME states:

```cpp id="3dm7is"
dp[i][j]
```

using SAME transition:

```cpp id="k3d1cj"
dp[i][k]
+
dp[k+1][j]
+
arr[i-1] * arr[k] * arr[j]
```

Only traversal order changes.

# 🚀 Memory Trick

## Forward Interval DP

```text id="zhiy98"
Small interval
→ Bigger interval
```

## Visualize Diagonals

```text id="8o0u9o"
Diagonal 1 → length 1
Diagonal 2 → length 2
Diagonal 3 → length 3
```

This “diagonal growth” is the core visual model of interval DP.

# 🧠 Matrix Chain Multiplication (MCM) — Complete Notes

Matrix Chain Multiplication is one of the **most important interval DP patterns**.

This pattern teaches:

* how to divide ranges
* how partition DP works
* why `k` loop exists
* how recursion splits intervals
* how cost is formed

It is the **parent pattern** of many hard DP problems:

* Burst Balloons
* Minimum Cost Tree
* Boolean Parenthesization
* Palindrome Partitioning
* Stick Cutting
* Merge Stones

---

# 📌 Core Problem

Suppose matrices are:

```text
A1, A2, A3, A4
```

Dimensions array:

```text
arr = [10, 20, 30, 40, 50]
```

Meaning:

| Matrix | Dimension |
| ------ | --------- |
| A1     | 10 × 20   |
| A2     | 20 × 30   |
| A3     | 30 × 40   |
| A4     | 40 × 50   |

---

# ⚠️ IMPORTANT

We are NOT multiplying matrices.

We are finding:

# 👉 Best order of multiplication

because matrix multiplication is associative.

Meaning:

```text
(A × B) × C
```

and

```text
A × (B × C)
```

give SAME RESULT

BUT cost differs.

---

# 🔥 Why Cost Differs

Suppose:

```text
A = 10×30
B = 30×5
C = 5×60
```

---

## Option 1

```text
((AB)C)
```

### Step 1

```text
(10×30) × (30×5)

Cost = 10×30×5 = 1500
Result matrix = 10×5
```

### Step 2

```text
(10×5) × (5×60)

Cost = 10×5×60 = 3000
```

Total:

```text
4500
```

---

## Option 2

```text
(A(BC))
```

### Step 1

```text
(30×5) × (5×60)

Cost = 30×5×60 = 9000
Result = 30×60
```

### Step 2

```text
(10×30) × (30×60)

Cost = 10×30×60 = 18000
```

Total:

```text
27000
```

---

# 🤯 Same answer but HUGE cost difference

That is why MCM exists. ([Algotree][1])

---

# 🧩 Matrix Representation

This confuses almost everyone initially.

---

# Suppose

```text
arr = [10, 20, 30, 40]
```

Then matrices are:

| Matrix | Size  |
| ------ | ----- |
| A1     | 10×20 |
| A2     | 20×30 |
| A3     | 30×40 |

---

# 🔥 Rule

```text
Ai = arr[i-1] × arr[i]
```

Very important.

---

# 🧠 Meaning of dfs(i, j)

This is the MOST IMPORTANT concept.

---

# Definition

```cpp
dfs(i, j)
```

means:

# 👉 Minimum multiplication cost to multiply matrices from i → j

---

# Example

```text
A1 A2 A3 A4
```

---

## dfs(1, 4)

means:

```text
minimum cost to multiply:

A1 × A2 × A3 × A4
```

---

## dfs(2, 3)

means:

```text
minimum cost for:

A2 × A3
```

---

# ⚠️ VERY IMPORTANT

`i` and `j` represent:

# MATRIX indices

NOT array indices.

---

# 🎯 Goal

We want:

```cpp
dfs(1, n-1)
```

because if array size is `n`

then matrices count is:

```text
n - 1
```

---

# 🌳 Main Idea of MCM

For every range:

```text
i → j
```

we try EVERY possible partition.

---

# Example

```text
A1 A2 A3 A4
```

Suppose:

```cpp
dfs(1,4)
```

We can split at:

---

## k = 1

```text
(A1) × (A2 A3 A4)
```

---

## k = 2

```text
(A1 A2) × (A3 A4)
```

---

## k = 3

```text
(A1 A2 A3) × (A4)
```

---

# THIS gives recurrence

```cpp
dfs(i,k) + dfs(k+1,j)
```

because:

* left side computes first
* right side computes first
* then final multiplication happens

---

# 🧠 Why dfs(i,k) + dfs(k+1,j)

Suppose:

```text
A1 A2 A3 A4
```

Split at:

```text
k = 2
```

Then:

```text
(A1 A2) × (A3 A4)
```

---

So:

Left work:

```cpp
dfs(1,2)
```

Right work:

```cpp
dfs(3,4)
```

Then combine both.

---

# 🌳 Recursive Division Diagram

```text
dfs(1,4)

                dfs(1,4)
              /     |      \
           k=1     k=2     k=3

        /      \   /   \   /    \
   dfs(1,1) dfs(2,4)
   
   dfs(1,2) dfs(3,4)

   dfs(1,3) dfs(4,4)
```

---

# 🔥 Base Case

If:

```cpp
i == j
```

means only ONE matrix exists.

Single matrix multiplication cost:

```text
0
```

because nothing to multiply.

---

# ✅ Base case

```cpp
if (i == j) return 0;
```

---

# 🔥 Final Multiplication Cost

MOST IMPORTANT PART.

---

# Suppose split

```text
(Ai...Ak) × (A(k+1)...Aj)
```

After left side multiplication:

we get ONE matrix.

After right side multiplication:

we get ONE matrix.

Now we multiply those two resulting matrices.

---

# 🧠 What dimensions do they have?

---

# Left side

```text
Ai...Ak
```

dimension becomes:

```text
arr[i-1] × arr[k]
```

---

# Right side

```text
A(k+1)...Aj
```

dimension becomes:

```text
arr[k] × arr[j]
```

---

# Visual

```text
Left  = arr[i-1] × arr[k]

Right = arr[k] × arr[j]
```

---

# Matrix multiplication rule

```text
(a×b) × (b×c)

Cost = a×b×c
```

Thus:

```text
arr[i-1] × arr[k] × arr[j]
```

---

# 🔥 THIS is the famous cost formula

```cpp
arr[i-1] * arr[k] * arr[j]
```

---

# 🧠 Why NOT arr[i] ?

This confusion is SUPER common.

Remember:

```text
Ai = arr[i-1] × arr[i]
```

So chain:

```text
Ai...Ak
```

starts from:

```text
arr[i-1]
```

and ends at:

```text
arr[k]
```

Thus dimension:

```text
arr[i-1] × arr[k]
```

---

# 🎯 Full Recurrence

```cpp
dfs(i,j) = min over all k

dfs(i,k)
+
dfs(k+1,j)
+
arr[i-1]*arr[k]*arr[j]
```

---

# 🌳 Full Recursive Tree Example

Suppose:

```text
arr = [10,20,30,40]

Matrices:
A1 = 10×20
A2 = 20×30
A3 = 30×40
```

Goal:

```mermaid
graph TD

A["dfs(1,3)"]

%% k = 1 split
A -->|"k = 1"| B["dfs(1,1)<br>cost = 0"]

A -->|"k = 1"| C["dfs(2,3)"]

C -->|"k = 2"| F["dfs(2,2)<br>cost = 0"]

C -->|"k = 2"| G["dfs(3,3)<br>cost = 0"]

F --> H["merge cost<br>20×30×40 = 24000"]

G --> H

H --> I["dfs(2,3) = 24000"]

B --> J["final merge<br>10×20×40 = 8000"]

I --> J

J --> K["total cost<br>0 + 24000 + 8000<br>= 32000"]


%% k = 2 split
A -->|"k = 2"| D["dfs(1,2)"]

D -->|"k = 1"| L["dfs(1,1)<br>cost = 0"]

D -->|"k = 1"| M["dfs(2,2)<br>cost = 0"]

L --> N["merge cost<br>10×20×30 = 6000"]

M --> N

N --> O["dfs(1,2) = 6000"]

A -->|"k = 2"| E["dfs(3,3)<br>cost = 0"]

O --> P["final merge<br>10×30×40 = 12000"]

E --> P

P --> Q["total cost<br>6000 + 0 + 12000<br>= 18000"]

K --> R["minimum = min(32000,18000)"]

Q --> R

R --> S["ANSWER = 18000"]
```

---

# 🧠 Understanding Execution Flow

This is DFS recursion.

Execution order:

```text
dfs(1,3)
 → dfs(1,1)
 → dfs(2,3)
 → dfs(2,2)
 → dfs(3,3)
```

then backtrack.

Exactly like subsequence recursion trees you like.

---

# 🧮 Complete Dry Run

---

# k = 1

```text
dfs(1,1) = 0

dfs(2,3)

Cost of dfs(2,3):

20×30×40 = 24000
```

Now combine:

```text
10×20×40 = 8000
```

Total:

```text
0 + 24000 + 8000
= 32000
```

---

# k = 2

```text
dfs(1,2)

10×20×30 = 6000

dfs(3,3)=0
```

Final combine:

```text
10×30×40 = 12000
```

Total:

```text
6000 + 0 + 12000
= 18000
```

---

# ✅ Minimum

```text
18000
```

---

# 📌 Recursive Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:

    int dfs(int i, int j, vector<int>& arr) {

        // Single matrix
        if (i == j) return 0;

        int minimumCost = INT_MAX;

        for (int k = i; k < j; k++) {

            int leftCost = dfs(i, k, arr);

            int rightCost =
                dfs(k + 1, j, arr);

            int finalMultiplyCost =
                arr[i - 1] * arr[k] * arr[j];

            int totalCost =
                leftCost +
                rightCost +
                finalMultiplyCost;

            minimumCost =
                min(minimumCost, totalCost);
        }

        return minimumCost;
    }

    int matrixMultiplication(vector<int>& arr) {

        int n = arr.size();

        return dfs(1, n - 1, arr);
    }
};
```

---

# ⏱ Complexity

Pure recursion:

```text
Exponential
```

because same ranges recomputed.

---

# 🧠 Overlapping Subproblems

```text
dfs(2,3)
dfs(1,2)
dfs(2,4)
```

repeated many times.

Thus memoization needed.

---

# 📦 Memoization Version

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
   public:

    int dfs(int i, int j,
            vector<int>& arr,
            vector<vector<int>>& dp) {

        if (i == j) return 0;

        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        int minimumCost = INT_MAX;

        for (int k = i; k < j; k++) {

            int leftCost =
                dfs(i, k, arr, dp);

            int rightCost =
                dfs(k + 1, j, arr, dp);

            int totalCost =
                leftCost +
                rightCost +
                arr[i - 1] * arr[k] * arr[j];

            minimumCost =
                min(minimumCost, totalCost);
        }

        return dp[i][j] = minimumCost;
    }

    int matrixMultiplication(vector<int>& arr) {

        int n = arr.size();

        vector<vector<int>> dp(
            n, vector<int>(n, -1));

        return dfs(1, n - 1, arr, dp);
    }
};
```

---

# 📊 DP Table Meaning

```cpp
dp[i][j]
```

means:

# 👉 minimum multiplication cost from matrix i → j

---

# 🧠 Pattern Recognition

If problem says:

* partition interval
* split at k
* left + right
* try all cuts
* minimize/maximize

THINK:

# 🚀 MCM PATTERN

---

# 🔥 Common MCM Pattern Formula

```cpp
for (int k = i; k < j; k++) {

    int left =
        dfs(i, k);

    int right =
        dfs(k + 1, j);

    ans =
        operation(left, right, k);
}
```

---

# 🧩 Why Some Problems Use

```cpp
dfs(i,k-1) + dfs(k,j)
```

instead?

Because partition definition changes.

---

# Example

In some problems:

```text
k itself belongs to RIGHT partition
```

instead of LEFT.

Then:

```cpp
left = dfs(i,k-1)
right = dfs(k,j)
```

---

# ⚠️ IMPORTANT

Both are SAME IDEA.

Only partition ownership differs.

---

# 🎯 In MCM specifically

We split:

```text
Ai...Ak
A(k+1)...Aj
```

Thus:

```cpp
dfs(i,k)
dfs(k+1,j)
```

---

# 🧠 Core Mental Model

Think:

```text
Choose final split point k
```

Then:

```text
Solve left interval
Solve right interval
Merge them
```

That is entire MCM.

---

# 📚 Famous Problems Based on MCM Pattern

| Problem                     | Platform                                                                                                                               |
| --------------------------- | -------------------------------------------------------------------------------------------------------------------------------------- |
| Matrix Chain Multiplication | [GeeksforGeeks MCM](https://www.geeksforgeeks.org/problems/matrix-chain-multiplication0303/1?utm_source=chatgpt.com)                   |
| Burst Balloons              | [LeetCode 312](https://leetcode.com/problems/burst-balloons/?utm_source=chatgpt.com)                                                   |
| Minimum Cost to Cut Stick   | [LeetCode 1547](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/?utm_source=chatgpt.com)                                     |
| Boolean Parenthesization    | [GeeksforGeeks Boolean Parenthesization](https://www.geeksforgeeks.org/problems/boolean-parenthesization5610/1?utm_source=chatgpt.com) |
| Palindrome Partitioning II  | [LeetCode 132](https://leetcode.com/problems/palindrome-partitioning-ii/?utm_source=chatgpt.com)                                       |

---

# 🧠 Ultimate Intuition

MCM is basically:

# 👉 “Where should I place the LAST partition?”

Every `k` means:

```text
final merge happens here
```

That single intuition unlocks the whole pattern. ([baeldung.com][2])

[1]: https://www.algotree.org/algorithms/dynamic_programming/matrix_chain_multiplication/?utm_source=chatgpt.com "Matrix Chain Multiplication Using Dynamic Programming :: AlgoTree"
[2]: https://www.baeldung.com/cs/matrix-sequence-product-dynamic-programming?utm_source=chatgpt.com "Matrix Chain Multiplication Using Dynamic Programming | Baeldung on Computer Science"

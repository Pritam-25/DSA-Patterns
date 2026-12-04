# Generating Subsequences (Recursion + Backtracking)

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [Understanding Subsequences](#2-understanding-subsequences)
3. [Approach: Take or Not Take](#3-approach-take-or-not-take)
4. [Recursion Tree](#4-recursion-tree)
5. [Generate All Subsequences](#5-generate-all-subsequences)
6. [Store All Subsequences](#6-store-all-subsequences)
7. [Subsequences with Sum K](#7-subsequences-with-sum-k)
8. [Count Subsequences with Sum K](#8-count-subsequences-with-sum-k)
9. [Print Any One Subsequence with Sum K](#9-print-any-one-subsequence-with-sum-k)
10. [Check Whether a Subsequence with Sum K Exists](#10-check-whether-a-subsequence-with-sum-k-exists)
11. [Complexity Analysis](#11-complexity-analysis)
12. [Quick Revision](#12-quick-revision)

## 1. Problem Statement

Given an array, generate all its **subsequences** using recursion.

For example:

```cpp
arr = [3, 1, 2]
```

The total number of subsequences is:


$$2^n = 2^3 = 8$$


A subsequence is obtained by deleting zero or more elements from the array without changing the relative order of the remaining elements.

## 2. Understanding Subsequences

For the array:

```cpp
arr = [3, 1, 2]
```

All possible subsequences are:

```text
[3, 1, 2]
[3, 1]
[3, 2]
[3]
[1, 2]
[1]
[2]
[]
```

**Important:** The empty subsequence `[]` is also a valid subsequence.

## 3. Approach: Take or Not Take

At every index, we have exactly two choices:

1. **Take** the current element and add it to the subsequence.
2. **Not Take** the current element and skip it.

We recursively explore both choices.

### Recursive function

```cpp
f(index, ds)
```

Where:

- `index` represents the current position in the array.
- `ds` represents the subsequence being constructed.

### Base case

When `index == arr.size()`, we have processed every element.

At this point, the current subsequence is complete, so we print or store it.

## 4. Recursion Tree

For the array `[3, 1, 2]`, each level represents a decision for one element.

- Left branch: **Take**
- Right branch: **Not Take**

The recursion tree explores all \(2^3 = 8\) possible subsequences.

![alt text](../diagrams/print_sub_sequence.excalidraw.dark.svg)

## 5. Generate All Subsequences

### C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void generateSubsequences(int index, vector<int>& arr, vector<int>& ds) {
    // Base case
    if (index == arr.size()) {
        // Print the current subsequence
        for (int x : ds) {
            cout << x << " ";
        }
        cout << endl;
        return;
    }

    // Take the current element
    ds.push_back(arr[index]);
    generateSubsequences(index + 1, arr, ds);

    // Backtrack
    ds.pop_back();

    // Not take the current element
    generateSubsequences(index + 1, arr, ds);
}

int main() {
    vector<int> arr = {3, 1, 2};
    vector<int> ds;

    generateSubsequences(0, arr, ds);

    return 0;
}
```

### Output

```text
3 1 2
3 1
3 2
3
1 2
1
2

```

The last line represents the empty subsequence.

### Why do we backtrack?

After exploring the **Take** branch, we remove the last inserted element using:

```cpp
ds.pop_back();
```

This restores the previous state before exploring the **Not Take** branch.

**Backtracking = Undo the current choice and explore another possibility.**

## 6. Store All Subsequences

Instead of printing subsequences directly, we can store them in a 2D vector.

### C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void generateSubsequences(int index, vector<int>& arr, vector<int>& ds, vector<vector<int>>& ans) {
    if (index == arr.size()) {
        ans.push_back(ds);
        return;
    }

    // Take
    ds.push_back(arr[index]);
    generateSubsequences(index + 1, arr, ds, ans);

    // Backtrack
    ds.pop_back();

    // Not take
    generateSubsequences(index + 1, arr, ds, ans);
}

int main() {
    vector<int> arr = {3, 1, 2};
    vector<int> ds;
    vector<vector<int>> ans;

    generateSubsequences(0, arr, ds, ans);

    for (const auto& subsequence : ans) {
        cout << "[ ";
        for (int x : subsequence) {
            cout << x << " ";
        }
        cout << "]" << endl;
    }

    return 0;
}
```

### Key Difference

| Printing                    | Storing                         |
| --------------------------- | ------------------------------- |
| Print at the base case      | `ans.push_back(ds)`             |
| Does not retain all results | Stores every subsequence        |
| Lower additional memory     | Requires memory for all results |

## 7. Subsequences with Sum K

### Problem

Given an array and an integer `k`, print all subsequences whose sum equals `k`.

Example:

```cpp
arr = [3, 1, 2]
k = 3
```

Valid subsequences:

```text
[3]
[1, 2]
```

### Approach

Maintain a running sum:

```cpp
sum
```

At every index:

- **Take:** Add `arr[index]` to the subsequence and increase `sum`.
- **Not Take:** Skip the element without changing `sum`.

At the base case, print the subsequence only if:

```cpp
sum == k
```

### C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void subsequencesSumK(int index, vector<int>& arr, vector<int>& ds, int sum, int k) {
    if (index == arr.size()) {
        if (sum == k) {
            for (int x : ds) {
                cout << x << " ";
            }
            cout << endl;
        }
        return;
    }

    // Take
    ds.push_back(arr[index]);
    subsequencesSumK(index + 1, arr, ds,
                    sum + arr[index], k);

    // Backtrack
    ds.pop_back();

    // Not take
    subsequencesSumK(index + 1, arr, ds, sum, k);
}

int main() {
    vector<int> arr = {3, 1, 2};
    vector<int> ds;
    int k = 3;

    subsequencesSumK(0, arr, ds, 0, k);

    return 0;
}
```

### Output

```text
3
1 2
```

### Pruning / Optimization

If **all array elements are non-negative**, we can stop exploring a branch whenever:

```cpp
sum > k
```

Why?

Once the sum exceeds `k`, adding more non-negative elements cannot bring it back down to `k`.

> **Important:** This pruning is not valid for arrays containing negative numbers.

### Optimized C++ Code (Non-negative Elements)

```cpp
#include <bits/stdc++.h>
using namespace std;

void subsequencesSumK(int index, vector<int>& arr, vector<int>& ds, int sum, int k) {
    // Pruning: valid only for non-negative elements
    if (sum > k) {
        return;
    }

    if (index == arr.size()) {
        if (sum == k) {
            for (int x : ds) {
                cout << x << " ";
            }
            cout << endl;
        }
        return;
    }

    // Take
    ds.push_back(arr[index]);
    subsequencesSumK(index + 1, arr, ds,
                    sum + arr[index], k);

    // Backtrack
    ds.pop_back();

    // Not take
    subsequencesSumK(index + 1, arr, ds, sum, k);
}

int main() {
    vector<int> arr = {3, 1, 2};
    vector<int> ds;
    int k = 3;

    subsequencesSumK(0, arr, ds, 0, k);

    return 0;
}
```

### Pruning Recursion Tree

![alt text](../diagrams/print_subsequence_prune.dark.svg)


## 8. Count Subsequences with Sum K

### Problem

Instead of printing all subsequences with sum `k`, return the **total count**.

For example:

```cpp
arr = [3, 1, 2]
k = 3
```

Valid subsequences:

```text
[3]
[1, 2]
```

Therefore:

```text
Answer = 2
```

### Approach

At every index, recursively calculate:

- Number of valid subsequences when we **Take** the element.
- Number of valid subsequences when we **Not Take** the element.

Add both results.

### C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int countSubsequencesSumK(int index, vector<int>& arr, int sum, int k) {
    if (index == arr.size()) {
        if (sum == k) {
            return 1;
        }
        return 0;
    }

    // Take
    int take = countSubsequencesSumK(
        index + 1, arr, sum + arr[index], k
    );

    // Not take
    int notTake = countSubsequencesSumK(
        index + 1, arr, sum, k
    );

    return take + notTake;
}

int main() {
    vector<int> arr = {3, 1, 2};
    int k = 3;

    cout << countSubsequencesSumK(0, arr, 0, k);

    return 0;
}
```

### Output

```text
2
```

### Recurrence

$$
f(i, sum) = f(i+1, sum+a[i]) + f(i+1, sum)
$$

Base case:

$$
f(n, sum) =
\begin{cases}
1 & \text{if } sum=k\\
0 & \text{otherwise}
\end{cases}
$$

## 9. Print Any One Subsequence with Sum K

### Problem

Print **only one** subsequence whose sum equals `k`.

If a valid subsequence is found, stop exploring the remaining recursion branches.

### Approach

The recursive function returns a `bool`:

- `true` — a valid subsequence has been found.
- `false` — no valid subsequence was found in this branch.

If the **Take** branch returns `true`, immediately return `true` without exploring the **Not Take** branch.

### C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

bool printOneSubsequenceSumK(int index, vector<int>& arr, vector<int>& ds, int sum, int k) {
    if (index == arr.size()) {
        return sum == k;
    }

    // Take
    ds.push_back(arr[index]);

    if (printOneSubsequenceSumK(index + 1, arr, ds, sum + arr[index], k)) {
        return true;
    }

    // Backtrack
    ds.pop_back();

    // Not take
    if (printOneSubsequenceSumK(index + 1, arr, ds, sum, k)) {
        return true;
    }

    return false;
}

int main() {
    vector<int> arr = {3, 1, 2};
    vector<int> ds;
    int k = 3;

    if (printOneSubsequenceSumK(0, arr, ds, 0, k)) {
        for (int x : ds) {
            cout << x << " ";
        }
    }

    return 0;
}
```

### Output

```text
3
```

### Important Observation

When the function returns `true`, we **do not backtrack** the successful path. The elements of the valid subsequence remain in `ds`, allowing us to print it in `main()`.

### Recursion Tree

For:

```cpp
arr = [3, 1, 2, 4]
k = 5
```

The recursion stops as soon as it finds a valid subsequence.

![alt text](../diagrams/print_no_of_subsequence_sum_k.excalidraw.dark.svg)

## 10. Check Whether a Subsequence with Sum K Exists

### Problem

Return `true` if at least one subsequence has sum `k`; otherwise return `false`. This version does not build or print the subsequence.

### Approach

At each index, try including or skipping the element. As soon as either recursive branch finds a valid subsequence, return `true` and stop searching.

### C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

bool hasSubsequenceSumK(int index, const vector<int>& arr, int sum, int k) {
    if (index == arr.size()) {
        return sum == k;
    }

    // Take the current element
    if (hasSubsequenceSumK(index + 1, arr, sum + arr[index], k)) {
        return true;
    }

    // Skip the current element
    return hasSubsequenceSumK(index + 1, arr, sum, k);
}

int main() {
    vector<int> arr = {3, 1, 2};
    int k = 3;

    cout << (hasSubsequenceSumK(0, arr, 0, k) ? "Yes" : "No");
    return 0;
}
```

### Output

```text
Yes
```

The search may stop early when a matching subsequence is found. In the worst case, it still checks up to `2^n` subsequences.

## 11. Complexity Analysis

Let `n` be the number of elements in the array.

### Generate All Subsequences

| Complexity          | Value                                            |
| ------------------- | ------------------------------------------------ |
| Time                | $O(2^n)$ recursive calls                         |
| Auxiliary space     | $O(n)$ recursion stack                           |
| Subsequence storage | Up to $O(n \cdot 2^n)$ if all results are stored |
| Space per sequence  | $O(n)$ average length                            |

When printing or copying each subsequence, the total output/copying cost can be $O(n \cdot 2^n)$.

### Sum K Variations

| Variation                         | Time                                  | Auxiliary Space |
| --------------------------------- | ------------------------------------- | --------------- |
| Print all subsequences with sum K | $O(2^n)$ worst case, plus output cost | $O(n)$          |
| Count subsequences with sum K     | $O(2^n)$                              | $O(n)$          |
| Print one subsequence with sum K  | $O(2^n)$ worst case; may stop early   | $O(n)$          |

## 12. Quick Revision

### Recursion Template

```cpp
void f(int index, vector<int>& ds) {
    if (index == n) {
        // Process subsequence
        return;
    }

    // Take
    ds.push_back(arr[index]);
    f(index + 1, ds);

    // Backtrack
    ds.pop_back();

    // Not take
    f(index + 1, ds);
}
```

### Remember

- Every element has **two choices**: Take or Not Take.
- For `n` elements, total subsequences = \(2^n\).
- The base case is `index == n`.
- Use `push_back()` to choose an element.
- Use `pop_back()` to backtrack.
- For sum K, maintain a running `sum`.
- For counting, return `take + notTake`.
- For printing one answer, return `bool` and stop early.
- Pruning with `sum > k` requires **non-negative array elements**.

**Core idea:** Recursion explores the choices; backtracking restores the state so the next choice can be explored independently.

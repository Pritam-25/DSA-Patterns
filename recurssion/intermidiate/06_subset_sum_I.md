# Subset Sum I

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [Core Idea](#2-core-idea)
3. [Step-by-Step Approach](#3-step-by-step-approach)
4. [Version 1: Take / Not Take](#4-version-1-take--not-take)
5. [Version 1: Recursion Tree](#5-version-1-recursion-tree)
6. [Version 1: C++ Implementation](#6-version-1-c-implementation)
7. [Version 2: Pruning](#7-version-2-pruning)
8. [Version 2: C++ Implementation](#8-version-2-c-implementation)
9. [Version 3: Early Stopping](#9-version-3-early-stopping)
10. [Version 3: C++ Implementation](#10-version-3-c-implementation)
11. [Complexity Analysis](#11-complexity-analysis)
12. [Version Comparison](#12-version-comparison)
13. [Key Observations](#13-key-observations)
14. [Quick Revision](#14-quick-revision)

## 1. Problem Statement

Given an array of positive integers and a target sum, determine whether there
exists a subset whose elements add up to the target.

Each element can be selected at most once.

Return:

```text
true  -> A subset with sum equal to target exists.
false -> No such subset exists.
```

Example:

```text
arr = [3, 1, 2]
target = 3
```

Valid subsets include:

```text
[3]
[1, 2]
```

Therefore, the answer is `true`.

## 2. Core Idea

At every index, there are two choices:

```text
1. TAKE     -> Include the current element.
2. NOT TAKE -> Exclude the current element.
```

Both choices move to `index + 1` because every element can be used only once.

The recursive state is:

```cpp
solve(index, target)
```

where:

- `index` is the current element.
- `target` is the remaining sum required.

The decision pattern is:

```text
solve(index, target)
    |
    |-- TAKE     -> solve(index + 1, target - arr[index])
    |
    `-- NOT TAKE -> solve(index + 1, target)
```

The important distinction from Combination Sum I is that the TAKE branch moves
to the next index. It does not stay at the current index because reuse is not
allowed.

## 3. Step-by-Step Approach

For each element:

1. Check whether the required target has become zero.
2. If it has, a valid subset has been found.
3. If all elements have been processed, no further subset can be formed.
4. Try including the current element.
5. Try excluding the current element.
6. Return `true` if either choice succeeds.

The base cases are:

```cpp
if (target == 0) {
    return true;
}

if (index == arr.size()) {
    return false;
}
```

For positive integers, a negative remaining target cannot lead to a solution,
so it can also be treated as an invalid state.

## 4. Version 1: Take / Not Take

The direct recursive solution explores both choices at every index.

### Decision Logic

| Choice   | Recursive call                          | Meaning                     |
| -------- | --------------------------------------- | --------------------------- |
| TAKE     | `solve(index + 1, target - arr[index])` | Include the current element |
| NOT TAKE | `solve(index + 1, target)`              | Exclude the current element |

This creates a binary recursion tree. Since every element has two possible
decisions, all possible subsets may be explored.

## 5. Version 1: Recursion Tree

For:

```text
arr = [3, 1, 2]
target = 3
```

```mermaid
graph TD
    A["solve(0, 3)"]

    A -->|"TAKE 3"| B["solve(1, 0) = true"]
    A -->|"NOT TAKE 3"| C["solve(1, 3)"]

    C -->|"TAKE 1"| D["solve(2, 2)"]
    C -->|"NOT TAKE 1"| E["solve(2, 3)"]

    D -->|"TAKE 2"| F["solve(3, 0) = true"]
    D -->|"NOT TAKE 2"| G["solve(3, 2) = false"]

    E -->|"TAKE 2"| H["solve(3, 1) = false"]
    E -->|"NOT TAKE 2"| I["solve(3, 3) = false"]
```

The first TAKE branch already finds a valid subset. However, if both recursive
results are computed before applying `||`, the NOT TAKE branch is still
evaluated.

## 6. Version 1: C++ Implementation

```cpp
#include <vector>

using namespace std;

class Solution {
public:
    bool solve(int index, int target, const vector<int>& arr) {
        if (target == 0) {
            return true;
        }

        if (index == arr.size() || target < 0) {
            return false;
        }

        bool take = solve(index + 1, target - arr[index], arr);
        bool notTake = solve(index + 1, target, arr);

        return take || notTake;
    }

    bool subsetSum(const vector<int>& arr, int target) {
        return solve(0, target, arr);
    }
};
```

This version is useful for understanding the binary recursion pattern. It does
not avoid TAKE calls that immediately produce a negative target.

## 7. Version 2: Pruning

Because all array elements are positive, selecting an element larger than the
remaining target cannot produce a valid subset.

Therefore, the TAKE branch is explored only when:

```cpp
arr[index] <= target
```

This removes invalid calls while preserving the same recursion structure.

## 8. Version 2: C++ Implementation

```cpp
#include <vector>

using namespace std;

class Solution {
public:
    bool solve(int index, int target, const vector<int>& arr) {
        if (target == 0) {
            return true;
        }

        if (index == static_cast<int>(arr.size())) {
            return false;
        }

        bool take = false;
        if (arr[index] <= target) {
            take = solve(index + 1, target - arr[index], arr);
        }

        bool notTake = solve(index + 1, target, arr);
        return take || notTake;
    }

    bool subsetSum(const vector<int>& arr, int target) {
        return solve(0, target, arr);
    }
};
```

This optimization is valid only because the input elements are positive. If
zero or negative values are allowed, this pruning rule must be reconsidered.

## 9. Version 3: Early Stopping

The problem asks whether at least one valid subset exists. Once a recursive
branch returns `true`, the remaining branches do not need to be explored.

The TAKE branch is attempted first. If it succeeds, return immediately;
otherwise, evaluate the NOT TAKE branch.

This is short-circuit evaluation expressed with explicit early returns.

## 10. Version 3: C++ Implementation

```cpp
#include <vector>

using namespace std;

class Solution {
public:
    bool solve(int index, int target, const vector<int>& arr) {
        if (target == 0) {
            return true;
        }

        if (index == static_cast<int>(arr.size())) {
            return false;
        }

        if (arr[index] <= target &&
            solve(index + 1, target - arr[index], arr)) {
            return true;
        }

        return solve(index + 1, target, arr);
    }

    bool subsetSum(const vector<int>& arr, int target) {
        return solve(0, target, arr);
    }
};
```

For the example `arr = [3, 1, 2]` and `target = 3`, the call
`solve(1, 0, arr)` returns `true`, and the result immediately propagates to
the caller. The NOT TAKE branch is not evaluated.

## 11. Complexity Analysis

Let:

- `n` be the number of elements.
- `T` be the target sum.

### Time Complexity

At each index, the recursion may choose TAKE or NOT TAKE. Therefore, the
worst-case number of recursive calls is proportional to the number of subsets:

```text
Worst-case time: O(2^n)
```

Pruning and early stopping reduce the number of calls in practice, but they do
not improve the worst-case asymptotic complexity.

If a valid subset is found along the first explored path, early stopping can
finish after at most `n` recursive levels:

```text
Best-case time: O(n)
```

### Auxiliary Space

The maximum recursion depth is `n`:

```text
Auxiliary space: O(n)
```

This excludes the input array and any output storage.

## 12. Version Comparison

| Feature                        | Explore all          | Pruning              | Early stopping |
| ------------------------------ | -------------------- | -------------------- | -------------- |
| TAKE / NOT TAKE choices        | Yes                  | Yes                  | Yes            |
| Skips invalid TAKE calls       | No                   | Yes                  | Yes            |
| Stops after finding a solution | No                   | No                   | Yes            |
| Worst-case time                | `O(2^n)`             | `O(2^n)`             | `O(2^n)`       |
| Best-case time                 | Depends on traversal | Depends on traversal | `O(n)`         |
| Auxiliary space                | `O(n)`               | `O(n)`               | `O(n)`         |

The third version is generally preferred when only a boolean answer is
required.

## 13. Key Observations

### 1. Why does TAKE move to `index + 1`?

```cpp
solve(index + 1, target - arr[index], arr);
```

Each element can be selected at most once. Moving forward ensures that the
current element cannot be selected again.

### 2. Why is `target == 0` the success condition?

```cpp
if (target == 0) {
    return true;
}
```

The selected elements already sum to the original target, so the current
subset is valid.

### 3. Why is `arr[index] <= target` a valid pruning condition?

All elements are positive. If the current element is greater than the
remaining target, selecting it makes the remaining target negative and cannot
lead to a valid solution.

### 4. Why does early stopping work?

The result is a boolean OR:

```cpp
TAKE || NOT_TAKE
```

Only one successful branch is required. Once TAKE returns `true`, evaluating
NOT TAKE cannot change the final answer.

### 5. Why can separate recursive assignments reduce short-circuiting?

In the following code, both calls execute before the OR operation:

```cpp
bool take = solve(...);
bool notTake = solve(...);

return take || notTake;
```

In contrast, this expression short-circuits:

```cpp
return solve(...) || solve(...);
```

If the first call returns `true`, C++ skips the second call.

### 6. What changes if negative numbers are allowed?

The `arr[index] <= target` pruning rule is no longer generally valid when
negative values are allowed. The recursion also needs safeguards against
different termination behavior. The implementations in this note assume
positive integers.

## 14. Quick Revision

### Recursion Pattern

```cpp
solve(index, target)
```

```text
TAKE     -> solve(index + 1, target - arr[index])
NOT TAKE -> solve(index + 1, target)
```

### Preferred Implementation

```cpp
bool solve(int index, int target, const vector<int>& arr) {
    if (target == 0) {
        return true;
    }

    if (index == static_cast<int>(arr.size())) {
        return false;
    }

    if (arr[index] <= target &&
        solve(index + 1, target - arr[index], arr)) {
        return true;
    }

    return solve(index + 1, target, arr);
}
```

### Remember

- Subset Sum I uses binary recursion.
- Each element has TAKE and NOT TAKE choices.
- Both choices move to `index + 1`.
- `target == 0` means a valid subset has been found.
- Positive elements allow pruning when `arr[index] > target`.
- Early stopping avoids unnecessary work after a valid subset is found.
- Worst-case time complexity is `O(2^n)`.
- Auxiliary recursion-stack space is `O(n)`.

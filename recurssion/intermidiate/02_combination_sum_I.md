# Combination Sum I (Backtracking)

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [Core Idea](#2-core-idea)
3. [Version 1: Take / Not Take (Binary Recursion)](#3-version-1-take--not-take-binary-recursion)
4. [Version 1: Recursion Tree](#4-version-1-recursion-tree)
5. [Version 1: C++ Implementation](#5-version-1-c-implementation)
6. [Version 2: For Loop (N-ary Recursion)](#6-version-2-for-loop-n-ary-recursion)
7. [Version 2: Recursion Tree](#7-version-2-recursion-tree)
8. [Version 2: C++ Implementation](#8-version-2-c-implementation)
9. [Complexity Analysis](#9-complexity-analysis)
10. [Take / Not Take vs For Loop](#10-take--not-take-vs-for-loop)
11. [Key Observations](#11-key-observations)
12. [Quick Revision](#12-quick-revision)

## 1. Problem Statement

Given:

```
arr = candidates; // Distinct positive integers
target;
```

Find all combinations such that:

- The sum of selected elements equals `target`.
- Reuse is allowed: An element can be selected multiple times.
- Order does not matter: Different permutations of the same combination are considered identical.

Example:

```
arr = [2, 3, 6, 7]
target = 7
```

Valid combinations:

```
[2, 2, 3]
[7]
```

## 2. Core Idea

At every index, we have two choices:

```
1. TAKE     → Stay at the same index (reuse allowed)
2. NOT TAKE → Move to the next index
```

This builds a recursion tree using DFS (Depth-First Search).

Important distinction:

- In ordinary subsequence generation, taking an element moves to `index + 1`.
- In Combination Sum I, taking an element keeps the same index because reuse is allowed.

## 3. Version 1: Take / Not Take (Binary Recursion)

### Recursion Pattern

```cpp
f(index, target)
```

Where:

- `index` represents the current candidate.
- `target` represents the remaining sum required.

### Base Cases

```cpp
if (target == 0) {
    // Store the current combination
}

if (target < 0 || index == n) {
    return;
}
```

### Decision Logic

| Choice   | Recursive call                      | Meaning                   |
| -------- | ----------------------------------- | ------------------------- |
| TAKE     | `solve(index, target - arr[index])` | Reuse the current element |
| NOT TAKE | `solve(index + 1, target)`          | Move to the next element  |

## 4. Version 1: Recursion Tree

For:

```
arr = [3, 1, 2]
target = 4
```

- Left branch: TAKE the current element.
- Right branch: NOT TAKE the current element.
- The TAKE branch stays at the same index.
- The NOT TAKE branch moves to the next index.

```
Binary Tree (2 branches)
Depth depends on target
```

![alt text](../diagrams/combination_sum_I_take_not_take.dark.svg)

## 5. Version 1: C++ Implementation

```cpp
class Solution {
public:
    void solve(int index, int target,
               vector<int>& ds,
               vector<int>& arr,
               vector<vector<int>>& ans) {

        // Valid combination found
        if (target == 0) {
            ans.push_back(ds);
            return;
        }

        // Invalid state
        if (index == arr.size() || target < 0) {
            return;
        }

        // TAKE (reuse same index)
        ds.push_back(arr[index]);

        solve(index, target - arr[index], ds, arr, ans);

        // BACKTRACK
        ds.pop_back();

        // NOT TAKE
        solve(index + 1, target, ds, arr, ans);
    }
};
```

## 6. Version 2: For Loop (N-ary Recursion)

### Core Idea

Instead of explicitly creating two branches using TAKE and NOT TAKE, use a loop to explore all available candidates from the current index.

```cpp
for (int i = index; i < arr.size(); i++)
```

Each loop iteration represents a possible TAKE choice.

### Decision Logic

```
Loop through candidates from the current index.

For each candidate:
    1. TAKE the candidate.
    2. Recursively reduce the target.
    3. Stay at index i to allow reuse.
    4. BACKTRACK.
```

This approach avoids writing an explicit NOT TAKE recursive call.

## 7. Version 2: Recursion Tree

For:

```
arr = [3, 2, 5]
target = 8
```

Each node can have multiple branches because the loop explores all available candidates from the current index.

```
N-ary Tree (multiple branches)
Cleaner than binary recursion
```

## 8. Version 2: C++ Implementation

```cpp
class Solution {
public:
    void solve(int index, int target,
               vector<int>& ds,
               vector<int>& arr,
               vector<vector<int>>& ans) {

        // Valid combination found
        if (target == 0) {
            ans.push_back(ds);
            return;
        }

        for (int i = index; i < arr.size(); i++) {

            // Optional pruning (valid for positive candidates)
            if (arr[i] > target) {
                continue;
            }

            // TAKE
            ds.push_back(arr[i]);

            // Reuse allowed: stay at index i
            solve(i, target - arr[i], ds, arr, ans);

            // BACKTRACK
            ds.pop_back();
        }
    }
};
```

## Recursion Tree

![alt text](../diagrams/combination_sum_loop_based.excalidraw.dark.svg)

## 9. Complexity Analysis

Let:

- $(n)$ = number of candidates.
- $(T)$ = target.
- $(M)$ = smallest candidate.

### Time Complexity

The recursion depth is bounded by:

$$ D = \left\lfloor \frac{T}{M} \right\rfloor $$

Because every selected element is positive and the smallest possible element is $(M)$.

A rough upper-bound intuition for the search tree is:

$$ O\left(n^{T/M}\right) $$

This is an upper-bound-style estimate, not a tight complexity formula. The actual number of recursive states depends on the candidate values and target.

The commonly used intuitive estimate is:

```
O(2^n)  → Not an accurate general bound for reuse-based recursion

O(n^(T/M)) → Rough search-tree upper-bound intuition
```

### Space Complexity

The maximum recursion depth is bounded by:

$O(T/M)$

The temporary combination can also contain at most $(O(T/M)$ elements.

If all valid combinations are stored, their output storage must be considered separately.

## 10. Take / Not Take vs For Loop

| Feature            | TAKE / NOT TAKE | FOR LOOP     |
| ------------------ | --------------- | ------------ |
| Recursion tree     | Binary          | N-ary        |
| Code clarity       | Medium          | Clean        |
| Interview use      | Acceptable      | Preferred    |
| Flexibility        | Good            | Better       |
| Duplicate handling | Harder          | Easier       |
| Explicit NOT TAKE  | Required        | Not required |

## 11. Key Observations

### 1. Why does reuse work?

```cpp
solve(i, target - arr[i]);
```

We stay at the same index `i`, allowing the current candidate to be selected again.

### 2. Why are permutation duplicates avoided?

```cpp
for (int i = index; i < arr.size(); i++)
```

We only move forward through the candidate indices.

This ensures that combinations are generated in a consistent index order rather than generating every permutation.

For example:

```
[2, 2, 3]  → Generated

[2, 3, 2]  → Not generated separately

[3, 2, 2]  → Not generated separately
```

### 3. Why is pruning valid?

```cpp
if (arr[i] > target) {
    continue;
}
```

Because all candidates are positive.

If the current candidate exceeds the remaining target, selecting it cannot produce a valid combination.

This pruning is especially effective when the candidates are sorted, because then all subsequent candidates will also be too large.

### 4. Why is `target == 0` the base case?

```cpp
if (target == 0) {
    ans.push_back(ds);
    return;
}
```

A remaining target of zero means the selected elements already form a valid combination.

We return immediately to avoid adding unnecessary elements.

## 12. Quick Revision

### Version 1: Take / Not Take

```cpp
// TAKE
ds.push_back(arr[index]);
solve(index, target - arr[index], ds, arr, ans);

// BACKTRACK
ds.pop_back();

// NOT TAKE
solve(index + 1, target, ds, arr, ans);
```

### Version 2: For Loop

```cpp
for (int i = index; i < arr.size(); i++) {
    ds.push_back(arr[i]);

    solve(i, target - arr[i], ds, arr, ans);

    ds.pop_back();
}
```

### Remember

- Combination Sum I allows unlimited reuse of candidates.
- Candidates are distinct and positive.
- TAKE → Stay at the same index.
- NOT TAKE → Move to the next index.
- For-loop recursion explores candidates from the current index onward.
- Moving forward prevents permutation duplicates.
- `target == 0` means a valid combination has been found.
- Positive candidates allow pruning when `arr[i] > target`.
- Backtracking removes the last selected candidate before exploring another choice.

### Mental Model

```
Subsequence:
    Take / Not Take
    index → index + 1

Combination Sum I:
    Take → Same index (reuse)
    Not Take → Next index

For-loop approach:
    Explore all candidates from the current index
    Recurse using i to allow reuse
```

## 🚀 Final Interview Tip

Prefer the FOR LOOP version for Combination Sum I because it is:

- Cleaner and easier to understand.
- More convenient for exploring multiple choices.
- Easier to adapt to related problems such as Combination Sum II.

# Combination Sum II

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [What Makes Combination Sum II Different](#2-what-makes-combination-sum-ii-different)
3. [Backtracking State](#3-backtracking-state)
4. [Step-by-Step Algorithm](#4-step-by-step-algorithm)
5. [Why Sorting and Duplicate Skipping Are Necessary](#5-why-sorting-and-duplicate-skipping-are-necessary)
6. [Recursion Tree](#6-recursion-tree)
7. [C++ Implementation](#7-c-implementation)
8. [Dry Run](#8-dry-run)
9. [Complexity Analysis](#9-complexity-analysis)
10. [Common Mistakes](#10-common-mistakes)
11. [Quick Revision](#11-quick-revision)

## 1. Problem Statement

Given an array `candidates` and a `target`, return every unique combination
whose elements add up to `target`.

Rules:

- Every array element can be used at most once.
- The input may contain duplicate values.
- A combination is unordered, so permutations are not different answers.
- The result must not contain duplicate combinations.

Example:

```text
candidates = [10, 1, 2, 7, 6, 1, 5]
target = 8
```

After sorting, the candidates are:

```text
[1, 1, 2, 5, 6, 7, 10]
```

The answer is:

```text
[
    [1, 1, 6],
    [1, 2, 5],
    [1, 7],
    [2, 6]
]
```

## 2. What Makes Combination Sum II Different

Combination Sum II has two independent restrictions:

1. `i + 1` is used after choosing an element, so the same array position cannot
   be used again.
2. Equal values are skipped when they are alternative choices at the same
   recursion level.

The second rule is about duplicate **branches**, not about banning duplicate
values entirely. For example, `[1, 1, 6]` is valid when the input contains two
different occurrences of `1`.

## 3. Backtracking State

The recursive function is:

```cpp
solve(index, target, current)
```

| State | Meaning |
|---|---|
| `index` | First candidate position available for the next choice |
| `target` | Sum still required |
| `current` | Combination built on the current path |

At one recursion level, the loop tries each possible next candidate:

```text
choose candidates[i]
    recurse from i + 1
    undo the choice
```

Moving forward through indices keeps every combination in non-decreasing
index order. Therefore `[1, 2, 5]` is explored, but `[2, 1, 5]` is not explored
as a separate permutation.

## 4. Step-by-Step Algorithm

1. Sort `candidates`.
2. If `target == 0`, copy the current combination into the answer.
3. Loop from `index` to the end of the array.
4. Skip a duplicate value at the same recursion level.
5. Because the array is sorted, stop when the current value is larger than the
   remaining target.
6. Add the candidate to `current`.
7. Recurse with `i + 1` and `target - candidates[i]`.
8. Remove the candidate before trying the next loop iteration.

The key duplicate check is:

```cpp
if (i > index && candidates[i] == candidates[i - 1]) {
    continue;
}
```

`i > index` means that the candidate is not the first choice at this level.
The first copy is allowed; later equal copies would start an identical branch.

## 5. Why Sorting and Duplicate Skipping Are Necessary

Consider:

```text
candidates = [1, 1, 2]
target = 3
```

Without duplicate skipping, choosing the first `1` and choosing the second `1`
as the first branch both lead to `[1, 2]`.

After sorting:

```text
solve(0, 3, [])
├── choose candidates[0] = 1
│   └── solve(1, 2, [1]) -> [1, 2]
├── skip candidates[1] = 1
└── choose candidates[2] = 2
```

The duplicate is skipped only at the root level. At a deeper level, another
`1` can still be selected:

```text
[1, 1, 2] is allowed when target and available occurrences permit it.
```

Sorting also makes this pruning safe:

```cpp
if (candidates[i] > target) {
    break;
}
```

Every later candidate is at least as large, so none can fit either.

## 6. Recursion Tree

For `candidates = [1, 1, 2, 5]` and `target = 3`:

```mermaid
graph TD
    A["solve(0, 3, [])"] -->|choose 1 at index 0| B["solve(1, 2, [1])"]
    A -.->|skip duplicate 1 at index 1| X["skip"]
    A -->|choose 2| C["solve(3, 1, [2])"]
    A -->|5 > target| Y["break"]
    B -->|choose 2| D["solve(3, 0, [1, 2])"]
    D -->|target == 0| E["record [1, 2]"]
    B -->|5 > target| F["break"]
    C -->|5 > target| G["break"]
```

The duplicate `1` is skipped only because it would create the same branch as
the first `1` at that level.

The repository also contains a loop-based recursion diagram:

![Combination Sum loop-based recursion](../diagrams/combination_sum_loop_based.excalidraw.dark.svg)

## 7. C++ Implementation

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
private:
    void solve(int index,
               int target,
               vector<int>& current,
               vector<int>& candidates,
               vector<vector<int>>& answer) {
        if (target == 0) {
            answer.push_back(current);
            return;
        }

        for (int i = index; i < candidates.size(); ++i) {
            // Do not start the same combination with the same value twice.
            if (i > index && candidates[i] == candidates[i - 1]) {
                continue;
            }

            if (candidates[i] > target) {
                break;
            }

            current.push_back(candidates[i]);
            solve(i + 1, target - candidates[i],
                  current, candidates, answer);
            current.pop_back();
        }
    }

public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<vector<int>> answer;
        vector<int> current;
        solve(0, target, current, candidates, answer);
        return answer;
    }
};
```

The three lines that define this problem are:

```cpp
sort(candidates.begin(), candidates.end());
if (i > index && candidates[i] == candidates[i - 1]) continue;
solve(i + 1, target - candidates[i], current, candidates, answer);
```

## 8. Dry Run

For:

```text
candidates = [1, 1, 2, 5, 6, 7, 10]
target = 8
```

Some successful paths are:

```text
[]                 remaining 8
take 1             remaining 7
    take 1         remaining 6
        take 6     remaining 0 -> [1, 1, 6]

take 1             remaining 7
    take 2         remaining 5
        take 5     remaining 0 -> [1, 2, 5]

take 1             remaining 7
    take 7         remaining 0 -> [1, 7]

take 2             remaining 6
    take 6         remaining 0 -> [2, 6]
```

When the first root-level `1` has been explored, the second root-level `1` is
skipped. This prevents a second copy of `[1, 1, 6]`, `[1, 2, 5]`, and `[1, 7]`.

## 9. Complexity Analysis

Let `m` be the number of input elements and `r` the number of returned
combinations. Sorting costs `O(m log m)`. The backtracking tree has at most
`O(2^m)` index-based choices, and copying each answer costs up to `O(m)`.

```text
Time:  O(m log m + 2^m * m)   (upper-bound intuition)
Stack: O(m)
Output: O(r * m)
```

The duplicate check and pruning usually make the actual search much smaller
than this upper bound.

## 10. Common Mistakes

### Reusing the same element

```cpp
solve(i, target - candidates[i], ...);      // wrong for Combination Sum II
solve(i + 1, target - candidates[i], ...);  // correct
```

### Skipping every equal value

```cpp
if (candidates[i] == candidates[i - 1]) continue; // too aggressive
```

The condition must include `i > index`; otherwise valid combinations containing
two equal occurrences can be lost.

### Forgetting to sort

The duplicate condition and `break` pruning both depend on sorted input.

## 11. Quick Revision

```text
sort the candidates
start at index
for every candidate from index:
    skip equal values at this level
    break when candidate > remaining target
    choose candidate
    recurse from i + 1
    undo choice
```

Combination Sum II means:

```text
duplicates may exist in the input
each occurrence is used at most once
duplicate result branches are skipped
```

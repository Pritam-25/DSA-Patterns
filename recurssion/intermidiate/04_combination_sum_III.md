# Combination Sum III

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [The Three Constraints](#2-the-three-constraints)
3. [Backtracking State](#3-backtracking-state)
4. [Step-by-Step Algorithm](#4-step-by-step-algorithm)
5. [Recursion Tree](#5-recursion-tree)
6. [C++ Implementation](#6-c-implementation)
7. [Dry Run](#7-dry-run)
8. [Pruning and Bounds](#8-pruning-and-bounds)
9. [Complexity Analysis](#9-complexity-analysis)
10. [Combination Sum I vs II vs III](#10-combination-sum-i-vs-ii-vs-iii)
11. [How to Identify the Correct Pattern](#11-how-to-identify-the-correct-pattern)
12. [Quick Revision](#12-quick-revision)

## 1. Problem Statement

Find every combination of exactly `k` distinct numbers chosen from `1` through
`9` whose sum is `n`.

Rules:

- Only numbers in the range `1..9` may be selected.
- A number can be selected at most once.
- Every answer must contain exactly `k` numbers.
- The sum of every answer must be `n`.
- Order does not matter.

Example:

```text
k = 3
n = 7
```

The only answer is:

```text
[[1, 2, 4]]
```

## 2. The Three Constraints

Combination Sum III is easier to reason about when each constraint is mapped
to one part of the recursion:

| Requirement | Recursion rule |
|---|---|
| Use numbers only once | Recurse from `i + 1` |
| Avoid permutations | Always choose from the forward range |
| Use exactly `k` numbers | Accept only when `current.size() == k` |
| Reach the required sum | Reduce `target` by `i` |
| Use only `1..9` | Loop while `i <= 9` |

Unlike Combination Sum II, the candidate range is already sorted and contains
no duplicate values. Therefore, no duplicate-skip condition is needed.

## 3. Backtracking State

The recursive function is:

```cpp
solve(index, target, current)
```

| State | Meaning |
|---|---|
| `index` | Smallest number that can be chosen next |
| `target` | Sum still required |
| `current` | Numbers selected on the current path |

At each node, the loop tries every number from `index` through `9`:

```text
choose i
    recurse with target - i and index i + 1
    undo i
```

Because choices are always increasing, `[1, 2, 4]` is generated but
`[2, 1, 4]` is never generated as a second permutation.

## 4. Step-by-Step Algorithm

1. If `target == 0`, record the path only when its size is exactly `k`.
2. If `current.size() == k`, no more numbers can be selected.
3. Iterate from `index` to `9`.
4. Since the candidates are increasing, stop when `i > target`.
5. Add `i` to the current path.
6. Recurse with `i + 1` and `target - i`.
7. Remove `i` before trying the next number.

The acceptance condition is intentionally both-sided:

```cpp
target == 0 && current.size() == k
```

Reaching the sum too early is not enough. For example, with `k = 3`, the path
`[7]` reaches target `7`, but it is not a valid answer because it has only one
number.

## 5. Recursion Tree

For `k = 2` and `n = 4`:

```text
solve(1, 4, [])
├── choose 1
│   └── solve(2, 3, [1])
│       ├── choose 2 -> solve(3, 1, [1, 2]) -> stop: size is k
│       └── choose 3 -> solve(3, 0, [1, 3]) -> record [1, 3]
├── choose 2
│   └── solve(3, 2, [2]) -> no valid completion
└── choose 3
    └── solve(4, 1, [3]) -> no valid completion
```

The valid path is `[1, 3]`; it reaches target `0` with exactly two numbers.

The repository diagram shows the same loop-based decision process:

![Combination Sum III recursion tree](../diagrams/combination_sum_III.excalidraw.dark.svg)

## 6. C++ Implementation

```cpp
#include <vector>

using namespace std;

class Solution {
private:
    void solve(int k,
               int target,
               int index,
               vector<int>& current,
               vector<vector<int>>& answer) {
        if (target == 0) {
            if (static_cast<int>(current.size()) == k) {
                answer.push_back(current);
            }
            return;
        }

        if (static_cast<int>(current.size()) == k) {
            return;
        }

        for (int i = index; i <= 9; ++i) {
            if (i > target) {
                break;
            }

            current.push_back(i);
            solve(k, target - i, i + 1, current, answer);
            current.pop_back();
        }
    }

public:
    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> answer;
        vector<int> current;
        solve(k, n, 1, current, answer);
        return answer;
    }
};
```

The important transition is:

```cpp
solve(k, target - i, i + 1, current, answer);
```

`target - i` records the sum contribution, while `i + 1` prevents reusing
number `i`.

## 7. Dry Run

For:

```text
k = 3
n = 7
```

```text
solve(3, 7, 1, [])
    choose 1 -> solve(3, 6, 2, [1])
        choose 2 -> solve(3, 4, 3, [1, 2])
            choose 3 -> remaining 1, stop
            choose 4 -> solve(3, 0, 5, [1, 2, 4])
                target == 0 and size == 3
                record [1, 2, 4]
```

After `[1, 2, 4]` is recorded, backtracking removes `4`, then `2`, then `1`
and explores the remaining choices. None can produce another three-number
combination with sum `7`.

## 8. Pruning and Bounds

### Current candidate exceeds the target

```cpp
if (i > target) {
    break;
}
```

All later candidates are larger than `i`, so they cannot reduce the remaining
target to zero using positive numbers.

### Too many numbers

```cpp
if (current.size() == k) {
    return;
}
```

The path cannot accept another number once it already contains `k` numbers.

### Optional stronger feasibility checks

The simple implementation is sufficient because the candidate range is fixed.
It can also be pruned using the smallest and largest possible sums:

- If fewer than `k - current.size()` numbers remain available, stop.
- If the smallest possible remaining sum is larger than `target`, stop.
- If the largest possible remaining sum is smaller than `target`, stop.

These checks improve pruning but are not required for correctness.

## 9. Complexity Analysis

There are only nine candidate numbers. The search can inspect subsets of
`{1, ..., 9}`, so the search-tree upper bound is:

```text
Time:   O(2^9) = O(1) for this fixed problem
Stack:  O(k)
Output: O(r * k), where r is the number of answers
```

For a generalized range `1..N`, the search bound becomes `O(2^N)`, with
additional cost for copying each returned combination.

## 10. Combination Sum I vs II vs III

All three problems use the same broad idea:

```text
choose a candidate
recurse
undo the choice
```

The constraints change the recursive transition and the stopping conditions.

| Feature | Combination Sum I | Combination Sum II | Combination Sum III |
|---|---|---|---|
| Candidate source | Given array | Given array | Fixed range `1..9` |
| Input duplicates | Usually distinct | May contain duplicates | None |
| Reuse | Allowed | Not allowed | Not allowed |
| Required length | Not fixed | Not fixed | Exactly `k` |
| Recursive index after choosing `i` | `i` | `i + 1` | `i + 1` |
| Remaining target | `target - candidates[i]` | `target - candidates[i]` | `target - i` |
| Duplicate skip | Not needed for distinct input | `i > index && a[i] == a[i - 1]` | Not needed |
| Sorting | Optional; useful for pruning | Required for skip and pruning | Already ordered |
| Main stopping condition | `target == 0` | `target == 0` | `target == 0` and size `k` |
| Typical loop | `i = index..n-1` | `i = index..n-1` | `i = index..9` |

### The recursive-index comparison

```cpp
// Combination Sum I: reuse is allowed
solve(i, target - candidates[i], ...);

// Combination Sum II: move past the chosen array position
solve(i + 1, target - candidates[i], ...);

// Combination Sum III: move past the chosen number
solve(i + 1, target - i, ...);
```

### The duplicate comparison

```text
Combination Sum I:
    no duplicate branch handling when candidates are distinct

Combination Sum II:
    sort input and skip equal values at the same level

Combination Sum III:
    range 1..9 is naturally unique, so no skip is required
```

### The acceptance comparison

```text
Combination Sum I:
    target == 0

Combination Sum II:
    target == 0

Combination Sum III:
    target == 0 AND current.size() == k
```

### One mental model for all three

```text
1. Decide what a loop iteration chooses.
2. Decide whether the chosen item can be reused.
3. Decide whether equal choices can start duplicate branches.
4. Decide whether the answer has a length requirement.
5. Add only the pruning rules justified by the input ordering and positivity.
```

## 11. How to Identify the Correct Pattern

Use this decision table before writing recursion:

| Question | If yes | Consequence |
|---|---|---|
| Can a candidate be reused? | Combination Sum I | Recurse with `i` |
| Can input values repeat? | Combination Sum II | Sort and skip same-level duplicates |
| Must every value be used once? | II or III | Recurse with `i + 1` |
| Is the candidate set exactly `1..9`? | Combination Sum III | Loop through `1..9` |
| Must the path contain exactly `k` values? | Combination Sum III | Check path size at target `0` |

The most common bug is copying the Combination Sum I transition into a
no-reuse problem. The index transition is not a small implementation detail:
it defines whether reuse is possible.

## 12. Quick Revision

```text
Combination Sum III:

candidate range: 1..9
choose each number at most once
keep choices increasing
stop when target is reached
accept only paths of length k
backtrack after every choice
```

Core loop:

```cpp
for (int i = index; i <= 9; ++i) {
    if (i > target) {
        break;
    }

    current.push_back(i);
    solve(k, target - i, i + 1, current, answer);
    current.pop_back();
}
```

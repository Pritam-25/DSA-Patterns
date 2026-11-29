# Subsets II

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [Core Idea](#2-core-idea)
3. [Step-by-Step Approach](#3-step-by-step-approach)
4. [Version 1: Generate and Deduplicate](#4-version-1-generate-and-deduplicate)
5. [Version 1: C++ Implementation](#5-version-1-c-implementation)
6. [Version 1: Recursion Tree](#6-version-1-recursion-tree)
7. [Version 2: Duplicate-Skipping Backtracking](#7-version-2-duplicate-skipping-backtracking)
8. [Version 2: C++ Implementation](#8-version-2-c-implementation)
9. [Version 2: Recursion Tree](#9-version-2-recursion-tree)
10. [Complexity Analysis](#10-complexity-analysis)
11. [Version Comparison](#11-version-comparison)
12. [Key Observations](#12-key-observations)
13. [Quick Revision](#13-quick-revision)

## 1. Problem Statement

Given an integer array that may contain duplicates, return all possible
subsets.

The result must satisfy:

- Every subset must be unique.
- The order of elements inside a subset does not matter.
- The order of subsets in the result does not matter.
- Each occurrence of an element can be used at most once.

Example:

```text
nums = [1, 2, 2]
```

The unique subsets are:

```text
[]
[1]
[2]
[1, 2]
[2, 2]
[1, 2, 2]
```

The subsets `[2]` and `[1, 2]` must not be generated more than once.

## 2. Core Idea

Subset generation is a depth-first search over choices to include or exclude
elements.

For an array without duplicates, the standard choices are:

```text
1. TAKE     -> Include the current element.
2. NOT TAKE -> Exclude the current element.
```

With duplicate values, different indices can produce the same subset. For
example, choosing the first `2` and choosing the second `2` from `[1, 2, 2]`
can create duplicate branches.

The standard solution is:

1. Sort the array so equal values are adjacent.
2. Use a loop to choose the next element.
3. Skip an equal value when it appears at the same recursion level.
4. Recurse with `i + 1` because each occurrence can be used only once.

The central duplicate condition is:

```cpp
if (i > index && nums[i] == nums[i - 1]) {
    continue;
}
```

This skips duplicate choices at the same level but still allows equal values
at different levels. Therefore, `[2, 2]` remains valid.

## 3. Step-by-Step Approach

For the optimized solution:

1. Sort `nums`.
2. Add the current subset to the answer because every node in the search tree
   represents a valid subset.
3. Iterate from `index` to the end of the array.
4. Skip `nums[i]` if it duplicates the previous value at the same level.
5. Add `nums[i]` to the current subset.
6. Recurse from `i + 1`.
7. Remove the last element to backtrack.

The recursive state is:

```cpp
solve(index, currentSubset)
```

where `index` is the first position available for the next choice.

## 4. Version 1: Generate and Deduplicate

The direct approach uses TAKE / NOT TAKE recursion to generate every subset.
Since duplicate values may produce duplicate subsets, store the generated
subsets in a `set<vector<int>>`.

### Strategy

```text
1. Sort the input.
2. Generate all 2^n index-based subsets.
3. Insert each subset into a set.
4. Convert the set to a vector and return it.
```

This approach is correct, but the set performs deduplication after duplicate
branches have already been explored.

## 5. Version 1: C++ Implementation

```cpp
#include <algorithm>
#include <set>
#include <vector>

using namespace std;

class Solution {
public:
    void generate(int index,
                  const vector<int>& nums,
                  vector<int>& current,
                  set<vector<int>>& uniqueSubsets) {
        if (index == static_cast<int>(nums.size())) {
            uniqueSubsets.insert(current);
            return;
        }

        // TAKE
        current.push_back(nums[index]);
        generate(index + 1, nums, current, uniqueSubsets);
        current.pop_back();

        // NOT TAKE
        generate(index + 1, nums, current, uniqueSubsets);
    }

    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        set<vector<int>> uniqueSubsets;
        vector<int> current;

        generate(0, nums, current, uniqueSubsets);

        return vector<vector<int>>(
            uniqueSubsets.begin(),
            uniqueSubsets.end()
        );
    }
};
```

## 6. Version 1: Recursion Tree

For each element, the binary recursion creates TAKE and NOT TAKE branches:

```text
                         []
                    /          \
                TAKE 1        SKIP 1
                 [1]           []
                /   \         /   \
           TAKE 2  SKIP 2  TAKE 2  SKIP 2
            [1,2]   [1]     [2]      []
```

Because the two `2` values are distinct indices, the tree contains different
paths that produce the same value-based subset. The set removes those
duplicates only after generation.

## 7. Version 2: Duplicate-Skipping Backtracking

The optimized solution uses a loop instead of explicitly creating a NOT TAKE
call.

At each recursion level, the loop considers every possible next element. If
the current value is equal to the previous value and is not the first choice
at this level, it is skipped.

### Duplicate-Skipping Rule

```cpp
if (i > index && nums[i] == nums[i - 1]) {
    continue;
}
```

The two conditions have different purposes:

- `i > index` means the current element is not the first choice at this level.
- `nums[i] == nums[i - 1]` means the current value duplicates the previous
  value.

Together, they skip duplicate branches at one level while preserving repeated
values in a subset at deeper levels.

## 8. Version 2: C++ Implementation

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    void solve(int index,
               const vector<int>& nums,
               vector<int>& current,
               vector<vector<int>>& answer) {
        // Every node represents one valid subset.
        answer.push_back(current);

        for (int i = index; i < nums.size(); ++i) {
            // Skip duplicate choices at the same recursion level.
            if (i > index && nums[i] == nums[i - 1]) {
                continue;
            }

            current.push_back(nums[i]);

            // Move forward because each occurrence can be used only once.
            solve(i + 1, nums, current, answer);

            current.pop_back();
        }
    }

    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        vector<vector<int>> answer;
        vector<int> current;

        solve(0, nums, current, answer);
        return answer;
    }
};
```

## 9. Version 2: Recursion Tree

For:

```cpp
nums = [1, 2, 2]
```

```mermaid
graph TD
    A["solve(0, [])<br/>add []"]

    A -->|"i=0: add 1"| B["solve(1, [1])<br/>add [1]"]
    A -->|"i=1: add 2"| F["solve(2, [2])<br/>add [2]"]
    A -.->|"i=2: skip duplicate 2"| X["Skipped"]

    B -->|"i=1: add 2"| C["solve(2, [1,2])<br/>add [1,2]"]
    B -.->|"i=2: skip duplicate 2"| Y["Skipped"]

    C -->|"i=2: add 2"| D["solve(3, [1,2,2])<br/>add [1,2,2]"]

    F -->|"i=2: add 2"| G["solve(3, [2,2])<br/>add [2,2]"]
```

The second `2` is skipped at the root level because it would create the same
subset branch as the first `2`. It is not skipped after choosing the first `2`
because it is then considered at a deeper recursion level and is allowed to
form `[2, 2]`.

## Code Dry Run

For `nums = [1, 2, 2]`:

![alt text](../diagrams/subset_sum_II_recursion_loop_based.excalidraw.dark.svg)

## 10. Complexity Analysis

Let:

- `n` be the number of input elements.
- `U` be the number of unique subsets.

### Version 1: Set-Based Deduplication

The binary recursion generates `2^n` index-based subsets. Each subset is
inserted into a balanced tree set. Comparing or copying a subset can take
`O(n)` in the worst case.

```text
Time:  O(2^n * (n + log U))
Space: O(U * n + n)
```

The `O(U * n)` term stores the unique subsets. The recursion stack and current
subset require `O(n)` additional space.

### Version 2: Duplicate-Skipping Backtracking

The optimized approach avoids duplicate branches and produces exactly `U`
unique subsets. Accounting for the cost of copying each output subset:

```text
Time:  O(U * n)
Space: O(U * n + n)
```

The `O(U * n)` output space is unavoidable when all subsets must be returned.
The auxiliary recursion stack and current subset use `O(n)` space.

## 11. Version Comparison

| Feature                      | Set-based recursion                | Duplicate-skipping backtracking |
| ---------------------------- | ---------------------------------- | ------------------------------- |
| Generates duplicate branches | Yes                                | No                              |
| Uses an ordered set          | Yes                                | No                              |
| Requires sorting             | Useful for consistent subset order | Required                        |
| Duplicate handling           | After generation                   | During generation               |
| Time complexity              | `O(2^n * (n + log U))`             | `O(U * n)`                      |
| Auxiliary recursion space    | `O(n)`                             | `O(n)`                          |
| Interview preference         | Acceptable baseline                | Preferred                       |

The second version is preferred because it prevents duplicate work instead of
performing it and removing duplicates later.

## 12. Key Observations

### 1. Why must the array be sorted?

Sorting places equal values next to each other. This makes it possible to
compare `nums[i]` with `nums[i - 1]` and skip duplicate choices.

### 2. Why is the condition `i > index` necessary?

Without `i > index`, equal values would be skipped at every depth. That would
incorrectly remove valid subsets such as `[2, 2]`.

The condition means:

```text
Skip duplicates only when they appear at the same recursion level.
```

### 3. Why does recursion use `i + 1`?

```cpp
solve(i + 1, nums, current, answer);
```

Each array occurrence can be used at most once. Moving to the next index
prevents the same occurrence from being selected again.

### 4. Why is every recursion state added to the answer?

Every current path represents one valid subset, including the empty subset.
Therefore, the answer is updated before the loop explores larger subsets.

### 5. Why does `[2, 2]` remain valid?

After selecting the first `2`, the second `2` is considered at a deeper level.
It is not skipped because `i == index` at that level, so the duplicate rule
does not apply.

### 6. What is backtracking doing?

```cpp
current.push_back(nums[i]);
solve(i + 1, nums, current, answer);
current.pop_back();
```

The element is added before exploring its branch and removed afterward so the
next loop iteration starts with the previous subset.

## 13. Quick Revision

### Preferred Pattern

```cpp
sort(nums.begin(), nums.end());

void solve(int index) {
    answer.push_back(current);

    for (int i = index; i < nums.size(); ++i) {
        if (i > index && nums[i] == nums[i - 1]) {
            continue;
        }

        current.push_back(nums[i]);
        solve(i + 1);
        current.pop_back();
    }
}
```

### Remember

- Sort the array before applying duplicate skipping.
- Add every recursion state because every state is a valid subset.
- Skip equal values only when they occur at the same recursion level.
- Use `i + 1` because each element occurrence can be selected once.
- The empty subset is included in the answer.
- Set-based deduplication is correct but performs duplicate work.
- Duplicate-skipping backtracking is the standard interview solution.

![alt text](image.png)
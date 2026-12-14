# Rotten Oranges — Multi-Source BFS

## Table of Contents

1. [Problem Statement](#1-problem-statement)
2. [Core Idea](#2-core-idea)
3. [Approach 1: Time in the Queue](#3-approach-1-time-in-the-queue)
4. [Approach 2: BFS by Layers](#4-approach-2-bfs-by-layers)
5. [Example Walkthrough](#5-example-walkthrough)
6. [Complexity](#6-complexity)
7. [Edge Cases and Common Mistakes](#7-edge-cases-and-common-mistakes)
8. [Quick Revision](#8-quick-revision)

## 1. Problem Statement

A grid contains:

- `0`: empty cell
- `1`: fresh orange
- `2`: rotten orange

Each minute, a rotten orange rots any fresh orange directly above, below, left, or right of it.

Return the minimum minutes needed to rot every orange. If some fresh orange can never rot, return `-1`.

## 2. Core Idea

This is a **multi-source BFS** problem:

- Add every initially rotten orange to the queue. They all start spreading at the same time.
- Each newly reached fresh orange becomes rotten and joins the queue.
- Mark an orange rotten when adding it to the queue. This prevents it from being enqueued more than once.
- Count fresh oranges as they rot. If any remain after BFS, they are unreachable.

There are two common ways to track elapsed time:

1. Store a time with each queued cell.
2. Process the queue one layer at a time, where each layer is one minute.

Both approaches return the same result.

## 3. Approach 1: Time in the Queue

Each queue entry contains `{row, column, time}`. A fresh neighbor reached from an orange at time `t` rots at time `t + 1`. Track the largest time reached.

```cpp
#include <algorithm>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;

        int rows = grid.size();
        int cols = grid[0].size();
        int fresh = 0;
        int minutes = 0;

        // Each entry stores: {row, column, time}.
        queue<pair<pair<int, int>, int>> q;

        // Add every initially rotten orange as a BFS source.
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 2) {
                    q.push({{r, c}, 0});
                } else if (grid[r][c] == 1) {
                    ++fresh;
                }
            }
        }

        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        while (!q.empty()) {
            auto current = q.front();
            q.pop();

            int row = current.first.first;
            int col = current.first.second;
            int time = current.second;

            // The last orange reached determines the total time.
            minutes = max(minutes, time);

            for (int d = 0; d < 4; ++d) {
                int nr = row + dr[d];
                int nc = col + dc[d];

                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                    continue;
                }

                if (grid[nr][nc] != 1) {
                    continue;
                }

                // Mark when enqueuing so no other orange adds it again.
                grid[nr][nc] = 2;
                --fresh;
                q.push({{nr, nc}, time + 1});
            }
        }

        return fresh == 0 ? minutes : -1;
    }
};
```

### How time is tracked

- Initial rotten oranges enter the queue at time `0`.
- Their fresh neighbors enter at time `1`.
- The next wave enters at time `2`, and so on.
- `minutes` stores the greatest time among all processed oranges.

## 4. Approach 2: BFS by Layers

Instead of storing time in every queue entry, process all oranges at the current BFS distance together. One complete layer represents one minute.

```cpp
#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;

        int rows = grid.size();
        int cols = grid[0].size();
        int fresh = 0;
        int minutes = 0;

        // The queue stores only cell coordinates.
        queue<pair<int, int>> q;

        // Add every initially rotten orange as a BFS source.
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 2) {
                    q.push({r, c});
                } else if (grid[r][c] == 1) {
                    ++fresh;
                }
            }
        }

        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        // Each iteration processes one minute's worth of spreading.
        while (!q.empty() && fresh > 0) {
            int layerSize = q.size();

            for (int i = 0; i < layerSize; ++i) {
                auto [row, col] = q.front();
                q.pop();

                for (int d = 0; d < 4; ++d) {
                    int nr = row + dr[d];
                    int nc = col + dc[d];

                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }

                    if (grid[nr][nc] != 1) {
                        continue;
                    }

                    // Mark when enqueuing to prevent duplicate visits.
                    grid[nr][nc] = 2;
                    --fresh;
                    q.push({nr, nc});
                }
            }

            // This layer rotted the next wave of oranges.
            ++minutes;
        }

        return fresh == 0 ? minutes : -1;
    }
};
```

### Why use `layerSize`?

At the start of a minute, `layerSize` records how many oranges are currently rotten and can spread. Newly rotten oranges are added to the queue, but they wait until the next iteration to spread. This models simultaneous spreading correctly.

## 5. Example Walkthrough

```text
2 1 1
1 1 0
0 1 1
```

Starting with the rotten orange at `(0, 0)`:

```text
Time 0: (0, 0)
Time 1: (0, 1), (1, 0)
Time 2: (0, 2), (1, 1)
Time 3: (2, 1)
Time 4: (2, 2)
```

All fresh oranges rot, and the final one rots at minute `4`. The answer is `4`.

## 6. Complexity

For a grid with `n` rows and `m` columns:

| Measure | Both approaches |
|---|---:|
| Time | `O(n × m)` |
| Queue space | `O(n × m)` |

Each cell is scanned initially and each fresh orange is enqueued at most once.

## 7. Edge Cases and Common Mistakes

- **No fresh oranges:** Return `0`.
- **Fresh oranges but no rotten oranges:** Return `-1`.
- **Unreachable fresh oranges:** Return `-1`.
- **Empty grid:** The code checks for an empty grid before accessing `grid[0]`.
- **Duplicate queue entries:** Mark a fresh orange rotten as soon as it is enqueued.
- **Wrong minute count in layer BFS:** Capture `layerSize` before processing the layer.
- **Modifying the input:** Both implementations change newly rotten cells in `grid` from `1` to `2`.

## 8. Quick Revision

- Add **all initial rotten oranges** to the queue.
- Visit only up, down, left, and right.
- Mark a fresh orange rotten when enqueuing it.
- **Time-in-queue version:** store `{row, column, time}` and track the maximum time.
- **Layer-size version:** process the queue a layer at a time; each layer is one minute.
- If fresh oranges remain, return `-1`; otherwise return the elapsed minutes.
- Both methods take `O(n × m)` time and `O(n × m)` queue space.
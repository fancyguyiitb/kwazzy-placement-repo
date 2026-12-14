# Shortest Safe Path in a Field with Landmines

## Problem

Given an `n x m` grid where `0` marks a landmine and `1` marks safe ground, find the length of the shortest path (counting cells) from any cell in the first column to any cell in the last column — where a cell counts as "safe to step on" only if **neither it nor any of its 4 neighbors** is a landmine (landmines are assumed to affect adjacent cells too). Return `-1` if no safe path exists.

Example:

```text
mat:
1 1 1 1
1 0 1 1
1 1 1 1
1 1 1 1
→ shortest safe path length = 4 (going straight across the top or bottom row, away from the
  landmine's blast radius at (1,1), which also makes (0,1), (2,1), (1,0), (1,2) unsafe)
```

---

## Intuition

This is an unweighted shortest-path problem on a grid, which is exactly what BFS is for — every move to an adjacent cell costs the same ("1" cell), so the first time BFS reaches any cell is guaranteed to be via the shortest path to it. Since the path can legally *start* at any safe cell in the first column, all of those starting cells can be seeded into the BFS queue together as a **multi-source BFS** — this still finds the true overall shortest path, since BFS processes cells in strictly increasing distance order regardless of how many sources it begins from.

The "safe" definition itself needs its own check: a cell only counts as safe if it's not a landmine *and* none of its 4 neighbors is a landmine either.

---

## Approach

**`isSafe(x, y, mat)`** — a cell is safe only if: in bounds, `mat[x][y] != 0`, **and** all 4 of its neighbors (where in bounds) are also `!= 0`.

**`shortestPath(mat)`**:
1. Seed the BFS queue with every safe cell in column `0`, each starting at `dist = 1`.
2. If no safe starting cell exists, return `-1` immediately.
3. Standard BFS: pop a cell, try its 4 neighbors; for any neighbor that's safe and reachable with a shorter distance than currently recorded, update its distance and enqueue it.
4. After BFS completes, the answer is the minimum `dist[i][m-1]` over every safe cell in the last column — or `-1` if none was ever reached.

---

## Code

```cpp
class Solution {
public:
    // Multi-source BFS: every safe cell in column 0 is a valid starting point (distance 1), so
    // all of them are seeded into the queue together rather than running a separate BFS from
    // each one — this still finds the true shortest path, since BFS naturally explores in
    // increasing-distance order regardless of how many sources it starts from.
    int shortestPath(vector<vector<int>> &mat) {
        int n = mat.size();
        int m = mat[0].size();

        vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
        queue<pair<int, int>> q;

        // Start BFS from every safe cell in the first column
        for(int i = 0; i < n; i++) {
            if(isSafe(i, 0, mat)) {
                dist[i][0] = 1;   // path length counts cells
                q.push({i, 0});
            }
        }

        if(q.empty())
            return -1;

        vector<int> dx = {-1, 1, 0, 0};
        vector<int> dy = {0, 0, -1, 1};

        while(!q.empty()) {
            auto [x, y] = q.front();
            q.pop();

            for(int i = 0; i < 4; i++) {
                int newX = x + dx[i];
                int newY = y + dy[i];

                if(isSafe(newX, newY, mat)) {

                    if(dist[newX][newY] > dist[x][y] + 1) {
                        dist[newX][newY] = dist[x][y] + 1;
                        q.push({newX, newY});
                    }
                }
            }
        }

        // Minimum distance to any safe cell in last column
        int ans = INT_MAX;

        for(int i = 0; i < n; i++) {
            if(isSafe(i, m - 1, mat))
                ans = min(ans, dist[i][m - 1]);
        }

        return ans == INT_MAX ? -1 : ans;
    }

    // A cell is only safe to step on if it's itself not a landmine AND none of its 4 neighbors
    // is a landmine either — landmines are assumed to affect adjacent cells too (standard
    // definition for this problem), so merely avoiding the landmine cell itself isn't sufficient.
    bool isSafe(int x, int y, vector<vector<int>> &mat) {
        int n = mat.size();
        int m = mat[0].size();

        // Out of bounds or landmine
        if(x < 0 || x >= n || y < 0 || y >= m || mat[x][y] == 0)
            return false;

        // Check adjacent cells for landmines
        vector<int> dx = {-1, 1, 0, 0};
        vector<int> dy = {0, 0, -1, 1};

        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if(nx >= 0 && nx < n &&
               ny >= 0 && ny < m &&
               mat[nx][ny] == 0) {
                return false;
            }
        }

        return true;
    }
};
```

---

## Example

Consider:

```text
1 1 1 1
1 0 1 1
1 1 1 1
1 1 1 1
```

```text
isSafe grid (unsafe cells marked X: either the landmine itself or adjacent to it):
1 X 1 1
X 0 1 1
1 X 1 1
1 1 1 1

Safe starting cells in column 0: (0,0), (2,0), (3,0) all have dist=1 seeded.
((1,0) is unsafe — adjacent to the landmine at (1,1).)

BFS spreads out from these; the shortest route to column 3 avoiding the unsafe zone
runs along, e.g., row 3: (0,0)->...(3,0)->(3,1)->(3,2)->(3,3), or similarly along row 0,
giving a shortest path length of 4.
```

`shortestPath(mat)` returns **4**.

---

## Complexity

- **Time:** `O(n * m)` — each cell is enqueued and processed at most once; `isSafe` is `O(1)` per call.
- **Space:** `O(n * m)` for the `dist` grid and the BFS queue.

---

## Pattern to Remember

```text
shortestPath(mat):
  seed queue with every safe cell in column 0, dist = 1
  if no safe starting cell: return -1
  standard BFS: for each popped (x,y), try all 4 neighbors;
    if neighbor safe and this path is shorter than its recorded dist, update and enqueue
  return min(dist[i][last column]) over safe i, or -1 if none reached
```

### Key Idea

> **"Shortest path from any of several starting points" doesn't need a separate BFS per start — seeding all valid starting cells into the SAME BFS queue up front still produces correct shortest distances, since BFS's distance-by-level guarantee holds regardless of how many sources are seeded simultaneously.**

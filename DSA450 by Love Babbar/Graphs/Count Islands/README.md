# Count Islands

Given a grid of `'L'` (land) and `'W'` (water) cells, counts the number of islands — where an island is a maximal group of land cells connected via any of the **8 surrounding directions** (horizontal, vertical, *and* diagonal), not just the usual 4 (horizontal/vertical) used in the more common "Number of Islands" variant.

## Class: `Solution`

| Member | Description |
|---|---|
| `int countIslands(vector<vector<char>>& grid)` | Scans every cell; whenever it finds an unvisited `'L'`, that's the start of a brand-new island — increments the count and flood-fills the whole island via `solveRec`. |
| `void solveRec(int i, int j, int n, int m, vector<vector<char>>& grid, vector<vector<int>> &visited)` | DFS flood fill: marks `(i, j)` visited, then recurses into all 8 neighboring cells. |

## Intuition

This is standard connected-components counting via flood fill, with one twist: because diagonal neighbors count as connected here, two land cells that would look like *separate* islands under 4-directional adjacency (e.g. two `L`s touching only at a corner) are actually part of the **same** island. The 8-direction offset arrays (`dx`/`dy`) simply enumerate every cell in the 3×3 neighborhood around `(i, j)`, excluding `(i, j)` itself — the same idea as the [Flood Fill algorithm](../Flood%20fill%20algo/README.md)'s 4-directional version, just with twice as many directions to check.

Since every reachable land cell in the same island gets marked `visited` during the flood fill that discovers the island's *first* cell (in row-major scan order), the outer double loop only ever triggers a brand-new `solveRec` call — and increments `ans` — the very first time it stumbles onto any given island; every other cell belonging to that island is already marked visited by the time the scan reaches it.

## How it works

1. `countIslands()` scans every cell `(i, j)` in row-major order.
2. Whenever it finds a cell that is land (`'L'`) and not yet visited, that's the "entry point" into an island the scan hasn't counted yet — increment `ans`, then call `solveRec(i, j, ...)` to mark the *entire* connected island as visited.
3. `solveRec(i, j, ...)`:
   - Base case: if `(i, j)` is out of bounds, already visited, or water (`'W'`), stop — there's nothing to do here.
   - Otherwise, mark `(i, j)` visited, then recurse into all 8 neighboring cells (`dx`/`dy` cover every combination of `{-1,0,1}` for both row and column offsets, except `(0,0)` itself).
4. Once every cell has been scanned, `ans` holds the total island count.

## Dry run

```
L L W W W
W L W W L
W W W L L
W W W W W
```

- `(0,0)` is unvisited land → `ans = 1`. Flood fill from `(0,0)`: `(0,0)` connects right to `(0,1)`, and `(0,1)` connects diagonally down to `(1,1)`. All three — `{(0,0), (0,1), (1,1)}` — get marked visited as one island. (Water and out-of-bounds neighbors like `(1,0)`, `(-1,*)` are skipped by the base case.)
- Scan continues: `(0,1)` and `(1,1)` are now visited, skipped. All water cells skipped.
- `(1,4)` is unvisited land → `ans = 2`. Flood fill from `(1,4)`: its 8 neighbors include `(2,3)` and `(2,4)`, both land — `(2,3)` and `(2,4)` are also directly adjacent to each other horizontally. All three — `{(1,4), (2,3), (2,4)}` — get marked visited as the second island.
- The remaining scan finds nothing new.

`countIslands` returns `2` — matching the two visually distinct diagonally-connected land clusters.

## Complexity

- Time: O(n·m) — each cell is visited and its 8 neighbors checked at most once across the whole flood fill process
- Space: O(n·m) for `visited`, plus up to O(n·m) worst-case recursion stack depth for a single flood fill spanning a large fully-connected island (a grid entirely filled with `'L'`, for instance) — for very large grids this risks a stack overflow, the same caveat noted for the [Flood Fill algorithm](../Flood%20fill%20algo/README.md)'s recursive implementation.

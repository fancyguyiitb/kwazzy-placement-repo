# Flood Fill Algorithm

Given a 2D grid (`image`), a starting pixel `(sr, sc)`, and a new `color`, repaints every pixel reachable from the start via up/down/left/right moves through pixels of the *same original color* — the classic "paint bucket" tool — using DFS.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color)` | Sets up a `visited` grid and kicks off `floodFillDfs` from `(sr, sc)`, returning the mutated `image`. |
| `void floodFillDfs(int row, int col, vector<vector<int>>& image, int color, vector<vector<int>>& visited, int n, int m)` | Recolors the current pixel, then recurses into any of its 4 neighbors that share the pixel's *original* color and haven't been visited yet. |

## Intuition

The tricky part of flood fill is that the pixel being recolored changes value the moment it's visited — so neighbors can't be compared against `image[row][col]` *after* it's already been overwritten with the new `color`, or the region-membership test would be comparing against the wrong value (and, if `color` happens to differ from the surrounding region's color, would incorrectly stop spreading immediately). The fix is simple but essential: **capture `originalColor = image[row][col]` before overwriting it**, and use that saved value — not the live pixel — as the "does this neighbor belong to the same region?" test for every neighbor of *this* pixel.

`visited` serves double duty: it prevents revisiting pixels (avoiding infinite recursion in a connected region, since neighbors point back at each other), and it also means the algorithm behaves correctly even in the edge case where `color` equals the original color — recoloring a pixel to the same color it already has doesn't create a false "different region" boundary, and `visited` alone stops the recursion from looping forever.

## How it works

1. `floodFill()` allocates an `n×m` (all-`0`) `visited` grid, runs `floodFillDfs(sr, sc, ...)`, and returns the mutated `image`.
2. `floodFillDfs(row, col, ...)`:
   - Marks `(row, col)` visited.
   - Saves `originalColor = image[row][col]` **before** changing anything.
   - Overwrites `image[row][col] = color`.
   - For each of the 4 cardinal neighbors: if it's on the grid, not yet visited, **and** its (still-unmodified) color equals `originalColor`, recurse into it.

## Dry run

`image = [[1,1,1],[1,1,0],[1,0,1]]`, `sr = 1`, `sc = 1`, `color = 2`

```
1 1 1        starting pixel (1,1), originalColor = 1
1 1 0   →    flood-fillable region (connected 1's from (1,1)): everything
1 0 1        except (2,2), which is only diagonally adjacent — not reachable
```

DFS order (each step's `originalColor` is captured from that pixel before it's overwritten):

| Visit | `(row,col)` | `originalColor` | Recolored to | Neighbors explored |
|---|---|---|---|---|
| 1 | `(1,1)` | 1 | 2 | up `(0,1)`=1 ✓ recurse; down `(2,1)`=0 ✗; left `(1,0)`=1 (visited later via a different branch, not yet visited now) ✓ *(but processed after the `(0,1)` branch returns)*; right `(1,2)`=0 ✗ |
| 2 | `(0,1)` | 1 | 2 | up invalid; down `(1,1)` already visited ✗; left `(0,0)`=1 ✓ recurse; right `(0,2)`=1 ✓ recurse |
| 3 | `(0,0)` | 1 | 2 | up invalid; down `(1,0)`=1 ✓ recurse; left invalid; right `(0,1)` already visited ✗ |
| 4 | `(1,0)` | 1 | 2 | up already visited ✗; down `(2,0)`=1 ✓ recurse; left invalid; right `(1,1)` already visited ✗ |
| 5 | `(2,0)` | 1 | 2 | up already visited ✗; down invalid; left invalid; right `(2,1)`=0 ✗ |
| 6 | `(0,2)` | 1 | 2 | up invalid; down `(1,2)`=0 ✗; left already visited ✗; right invalid |
| — back at `(1,1)` | — | — | — | down `(2,1)`=0 ✗ (already checked); left `(1,0)` now visited ✗; right `(1,2)`=0 ✗ |

Final `image`:
```
2 2 2
2 2 0
2 0 1
```

Every `1`-pixel connected to `(1,1)` through up/down/left/right moves became `2`; the isolated `0`s and the disconnected `1` at `(2,2)` (only diagonally adjacent, which doesn't count) are untouched.

## Complexity

- Time: O(n·m) — each pixel is visited and processed at most once
- Space: O(n·m) for `visited`, plus O(n·m) worst-case recursion stack depth (a fully-connected same-color grid recurses once per pixel) — for very large grids, this could risk a stack overflow where an equivalent BFS/iterative-stack version would not.

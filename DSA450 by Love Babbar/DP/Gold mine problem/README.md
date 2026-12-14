# Gold Mine Problem

## Problem
Given an `n×m` grid `mat` where `mat[i][j]` is the amount of gold in cell `(i, j)`, a miner starts in **any** cell of the first column and repeatedly moves one step to the right, up-right (diagonally), or down-right (diagonally) — never left or backward — collecting the gold in every cell visited, until reaching the last column. Find the maximum total gold collectible.

## Approach
State: `solve(i, j)` = maximum gold collectible starting from cell `(i, j)` and moving forward to the last column.

Base case: `(i, j)` out of bounds → `0` (no gold, path ends here).

Transition: from `(i, j)`, the miner picks whichever of the three forward moves yields the most gold from there on:
```
solve(i, j) = mat[i][j] + max(
    solve(i-1, j+1),   // up-right
    solve(i,   j+1),   // right
    solve(i+1, j+1)    // down-right
)
```
The final answer is the best starting point in column `0`: `max(solve(i, 0))` over all rows `i`.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion directly on `(i, j)`. Exponential time, since the same `(i, j)` gets recomputed from many different starting cells and paths.
2. **`solveMem`** — Top-down memoization with `dp[i][j]`, `-1` sentinel for "not yet computed". O(n·m) time.
3. **`solveTab`** — Bottom-up tabulation. The column loop must be the **outer** loop (filling `j` from `m-1` down to `0`), because every cell's value depends on cells in column `j+1` — computing by rows instead would try to read `dp[i-1][j+1]` before it exists (exactly what the code's own comment flags). This is the version `maxGold()` (the entry point) actually calls; after filling the table, it scans column `0` for the maximum.
4. **`solveSpaceOptimisation`** — Intended to collapse the 2D table down to two 1D arrays (`curr`, `next`, one column each), since `dp[*][j]` only ever depends on column `j+1`. See Note below — as written, it doesn't actually achieve this.

## Dry run

`mat = [[1,3,3],[2,1,4],[0,6,4]]`, `n = 3`, `m = 3`

`solveTab` fills `dp[i][j]` column by column, from `j = 2` down to `j = 0`:

**Column `j = 2`** (last column — no cells to the right, so every direction is out of bounds and contributes `0`):
`dp[0][2] = 3`, `dp[1][2] = 4`, `dp[2][2] = 4`

**Column `j = 1`**:
- `dp[0][1] = mat[0][1] + max(0, dp[0][2], dp[1][2]) = 3 + max(0,3,4) = 3+4 = 7`
- `dp[1][1] = mat[1][1] + max(dp[0][2], dp[1][2], dp[2][2]) = 1 + max(3,4,4) = 1+4 = 5`
- `dp[2][1] = mat[2][1] + max(dp[1][2], dp[2][2], 0) = 6 + max(4,4,0) = 6+4 = 10`

**Column `j = 0`**:
- `dp[0][0] = mat[0][0] + max(0, dp[0][1], dp[1][1]) = 1 + max(0,7,5) = 1+7 = 8`
- `dp[1][0] = mat[1][0] + max(dp[0][1], dp[1][1], dp[2][1]) = 2 + max(7,5,10) = 2+10 = 12`
- `dp[2][0] = mat[2][0] + max(dp[1][1], dp[2][1], 0) = 0 + max(5,10,0) = 0+10 = 10`

`maxGold = max(dp[0][0], dp[1][0], dp[2][0]) = max(8, 12, 10) = 12`

Tracing the winning path from `dp[1][0] = 12`: start at `(1,0)` (gold `2`) → down-right to `(2,1)` (gold `6`, since `dp[2][1]`'s best came from its own down-right/right choice) → right to `(2,2)` (gold `4`). Total: `2 + 6 + 4 = 12`.

## Complexity
- Time: O(n·m) for `solveMem`/`solveTab`, O(3ⁿ) worst case for `solveRec`
- Space: O(n·m) for `solveMem`/`solveTab`'s 2D table; `solveSpaceOptimisation` is *intended* to be O(n) — see Note
- `solveSpaceOptimisation`'s `curr`/`next` update logic itself is correct: `curr[i] = mat[i][j] + max(next[i-1], next[i], next[i+1])` (bounds-checked) correctly mirrors `dp[i][j] = mat[i][j] + max(dp[i-1][j+1], dp[i][j+1], dp[i+1][j+1])`, treating `next` as "column `j+1`" and `curr` as "column `j`" being filled

## Note
`solveSpaceOptimisation` declares `vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));` on line 17 — a full `(n+1)×(m+1)` 2D table — but never reads from or writes to it anywhere in the function; the actual computation uses only `curr` and `next`. This unused allocation defeats the stated purpose of the function (reducing space from O(n·m) to O(n)): as written, it still allocates O(n·m) memory even though it never uses it, so the *intended* space savings aren't actually realized (the computation itself, ignoring that stray line, is correct and does only need O(n) auxiliary space).

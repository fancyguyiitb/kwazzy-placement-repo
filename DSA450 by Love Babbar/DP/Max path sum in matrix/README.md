# Maximum Path Sum in Matrix

## Problem
Given a matrix `mat`, find the maximum sum path starting from any cell in the first row and ending at any cell in the last row. From a cell `(row, col)`, you can move to `(row+1, col-1)`, `(row+1, col)`, or `(row+1, col+1)` (down-left, straight down, or down-right).

## Approach
State: `solve(row, col)` = maximum path sum starting from `(row, col)` and ending somewhere in the last row.

Base case: if `row == n - 1` (last row), the path ends here, so the answer is just `mat[row][col]`.

Otherwise, recurse into the three reachable cells in the next row (`isValid` guards against out-of-bounds columns) and take:
```
dp[row][col] = mat[row][col] + max(leftDiag, down, rightDiag)
```

The final answer is `max` of `solve(0, col)` over every starting column in the first row (see `maximumPath`).

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion accumulating `currSum` top-down and updating a shared `maxSum` on reaching the last row. Exponential time (no memoization).
2. **`solveMem`** — Top-down memoization with `dp[row][col]`. O(n*m) time, O(n*m) space.
3. **`solveTab`** — Bottom-up tabulation, iterating rows from bottom to top. Same complexity, iterative.
4. **`solveSpaceOptimised`** — Since row `dp[row]` only depends on `dp[row + 1]`, only two rows (`curr`/`next`) are kept instead of the full table. O(n*m) time, O(m) space.

`maximumPath` (the entry point used by the judge) calls `solveSpaceOptimised` once per starting column in the first row.

## Complexity
- Time: O(n*m) for the memoized/tabulated/space-optimized versions (recomputed per starting column for `solveSpaceOptimised`, so effectively O(n*m^2) as called from `maximumPath`)
- Space: O(m) (space-optimized version), O(n*m) (memoization/tabulation versions)

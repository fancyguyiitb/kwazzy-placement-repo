# Unbounded Knapsack (With Duplicates)

## Problem
Given `n` items, each with a value `val[i]` and weight `wt[i]`, and a knapsack of capacity `capacity`, find the maximum total value achievable by picking items such that total weight `<= capacity`. Unlike 0/1 knapsack, each item can be picked **any number of times** (unbounded / with repetition).

## Approach
State: `solve(idx, cap)` = maximum value achievable using only items `val[idx..n-1]`, `wt[idx..n-1]`, within remaining capacity `cap`.

Base case: `idx >= n` → `0` (no items left to consider, nothing more can be added).

Transition, at each `(idx, cap)`, two choices:
- **`incl`** — take one more unit of item `idx` (only if it fits: `wt[idx] <= cap`): recurse into `solve(idx, cap - wt[idx])` and add `val[idx]`. This recurses on the **same** `idx`, not `idx+1` — since repetition is allowed, staying at `idx` keeps the option to take item `idx` again on the next call. (Not taking it further is captured naturally by the `excl` branch instead, since going deeper into `incl` again just tries taking `idx` one more time.)
- **`excl`** — stop considering item `idx` for good: `solve(idx + 1, cap)`.

```
dp[idx][cap] = max(val[idx] + dp[idx][cap - wt[idx]],   // take item idx again (if it fits)
                     dp[idx + 1][cap])                    // move on, never use item idx again
```

This is the mirror image of the [Minimum Cost to Fill Given Weight](../Minimum%20Cost%20to%20Fill%20Given%20Weight/README.md) problem — same unbounded "stay at `idx` to reuse it" recursion shape, but maximizing value under a capacity constraint instead of minimizing cost to hit an exact weight.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion, re-deriving both branches from scratch every call. Exponential time.
2. **`solveMem`** — Top-down memoization with `dp[idx][cap]`, using `-1` as the "not yet computed" sentinel (valid here since `val`/achievable totals are assumed non-negative, so `-1` can't be confused with a real answer).
3. **`solveTab`** — Bottom-up tabulation, filling `dp[idx][cap]` for `idx` from `n-1` down to `0`, so `dp[idx+1][*]` (needed by `excl`) is always already computed when row `idx` is filled. This is the version `knapSack()` (the entry point) actually calls.

## Dry run

`val = [10, 40, 50, 70]`, `wt = [1, 3, 4, 5]`, `capacity = 8` (a well-known textbook example)

Full `solveTab` table (`dp[idx][cap]`), filled bottom-up from `idx = 3` to `idx = 0`:

| idx (wt/val) \ cap | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|---|
| 4 (base, no items left) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 3 (wt 5, val 70) | 0 | 0 | 0 | 0 | 0 | 70 | 70 | 70 | 70 |
| 2 (wt 4, val 50) | 0 | 0 | 0 | 0 | 50 | 70 | 70 | 70 | **100** |
| 1 (wt 3, val 40) | 0 | 0 | 0 | 40 | 50 | 70 | 80 | 90 | **110** |
| 0 (wt 1, val 10) | 0 | 10 | 20 | 40 | 50 | 70 | 80 | 90 | **110** |

Key transitions for the final answer:
- `dp[2][8] = 100`: two units of the weight-4/value-50 item (`val[2] + dp[2][4] = 50 + 50`).
- `dp[1][8] = max(val[1] + dp[1][5], dp[2][8]) = max(40 + 70, 100) = 110` — one weight-3/value-40 item plus `dp[1][5] = 70`, which itself resolves to one weight-5/value-70 item (`dp[1][5]` inherited its value from `excl = dp[2][5] = 70`, since a weight-3 item can't beat that at capacity 5). Net picks: one item of weight 3 (val 40) + one item of weight 5 (val 70) = weight 8, value 110.
- `dp[0][8] = max(val[0] + dp[0][7], dp[1][8]) = max(10 + 90, 110) = 110` — using the weight-1 item is never better here, so the answer stays at `dp[1][8] = 110`.

`solveTab` returns `dp[0][8] = 110`, achieved by picking one item of weight 3 (value 40) and one item of weight 5 (value 70) — beating the naive "two weight-4 items" combination (value 100) shown at `dp[2][8]`.

## Complexity
- Time: O(n·capacity) for `solveMem`/`solveTab`, O(2ⁿ) worst case for `solveRec`
- Space: O(n·capacity) for the `dp` table, plus O(n) recursion stack depth

## Note
In `solveTab`, `dp` is sized `(n+1) × (capacity+1)` and initialized to `-1`, but the loop only fills rows `idx = n-1` down to `0` — row `idx = n` (the base row) is never explicitly written, so `dp[n][cap]` stays at its initial `-1` rather than the conceptual base value of `0`. This is silently harmless only because `val[i]` is assumed non-negative: whenever `dp[n][cap]` is read as `excl`, `incl` is always `>= 0` and so wins the `max()` anyway. With negative values allowed, this row would need to be explicitly initialized to `0` for correctness.

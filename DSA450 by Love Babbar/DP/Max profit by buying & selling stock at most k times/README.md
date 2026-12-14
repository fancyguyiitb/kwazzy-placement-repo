# Max Profit by Buying & Selling Stock At Most K Times

## Problem
Given an array `prices` where `prices[i]` is the stock price on day `i`, and an integer `k`, find the maximum profit achievable using **at most `k` transactions** (a transaction = one buy followed by one sell; you must sell before buying again, i.e. no holding more than one share at a time).

## Approach
State: `solve(idx, buy, limit)` = maximum profit obtainable from day `idx` onward, where:
- `buy = 1` means "not currently holding a stock" (free to buy today, or wait).
- `buy = 0` means "currently holding a stock" (free to sell today, or keep holding).
- `limit` = how many completed buy-sell pairs (transactions) are still allowed.

Base case: `idx >= prices.size()` (ran out of days) or `limit <= 0` (no transactions left) → `0`.

Transition:
```
if buy == 1 (free to buy):
    solve(idx, 1, limit) = max(-prices[idx] + solve(idx+1, 0, limit),   // buy today
                                 0 + solve(idx+1, 1, limit))             // wait

if buy == 0 (holding a stock):
    solve(idx, 0, limit) = max(prices[idx] + solve(idx+1, 1, limit-1),  // sell today (consumes one transaction)
                                 0 + solve(idx+1, 0, limit))             // keep holding
```

The `limit` is only decremented on a **sell**, since a transaction is defined by its completion (buy + sell), and it's the sell step that closes one out. The entry point is `solve(0, 1, k)` — start on day 0, not holding anything, with all `k` transactions still available.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion on `(idx, buy, limit)`. Exponential time.
2. **`solveMem`** — Top-down memoization with a 3D `dp[idx][limit][buy]`, `-1` sentinel for "not yet computed". O(n·k) time, O(n·k) space.
3. **`solveTab`** — Bottom-up tabulation, filling the same 3D `dp[idx][limit][buy]` for `idx` from `n-1` down to `0`. The `lim` loop starts at `1` (not `0`) specifically to avoid ever writing to the `lim - 1` index when `lim = 0` — the `lim = 0` row is left at its initial `0`, which is exactly the correct base-case value ("no transactions left → no profit").
4. **`solveSpaceOptimised`** — Same recurrence as `solveTab`, but since `dp[idx][*][*]` only ever depends on `dp[idx+1][*][*]`, the full `n`-deep table collapses to two 2D arrays, `curr` and `next` (each `(limit+1) × 2`), with `next = curr` copied at the end of each `idx` iteration. This is the version `maxProfit()` (the entry point) actually calls.

All four compute the same answer; only `solveSpaceOptimised` is wired up to `maxProfit()`, the other three are left in the file as the earlier steps of the recursion → memoization → tabulation → space-optimization progression.

## Dry run

`prices = [3, 2, 6, 5, 0, 3]`, `k = 2` (a well-known example; expected answer `7`)

Table below shows `dp[idx][lim][buy]` (as computed by `solveTab`; `solveSpaceOptimised` computes the identical values, just without keeping every `idx` row), filled bottom-up from `idx = 5` to `idx = 0`. `lim = 0` stays `0` throughout (never written by the loop, which starts at `lim = 1`):

| idx (price) | lim=1, buy=0 | lim=1, buy=1 | lim=2, buy=0 | lim=2, buy=1 |
|---|---|---|---|---|
| 6 (base, out of days) | 0 | 0 | 0 | 0 |
| 5 (price 3) | 3 | 0 | 3 | 0 |
| 4 (price 0) | 3 | 3 | 3 | 3 |
| 3 (price 5) | 5 | 3 | 8 | 3 |
| 2 (price 6) | 6 | 3 | 9 | 3 |
| 1 (price 2) | 6 | 4 | 9 | 7 |
| 0 (price 3) | 6 | 4 | 9 | **7** |

Key transitions leading to the answer:
- `dp[3][2][0] = 8`: at price `5`, holding a stock with 2 transactions available — selling today gives `5 + dp[4][1][1] = 5 + 3 = 8` (better than continuing to hold, `dp[4][2][0] = 3`). This corresponds to having bought at price `0`... but that's day 4, which comes *after* day 3 — so trace forward instead: this cell represents "if I were already holding by day 3," which the optimal path doesn't actually use (see below).
- `dp[1][2][1] = 7`: at price `2`, free to buy, 2 transactions available — buying today gives `-2 + dp[2][2][0] = -2 + 9 = 7` (beats waiting, `dp[2][2][1] = 3`). `dp[2][2][0] = 9` itself came from selling at price `6` (day 2): `6 + dp[3][1][1] = 6 + 3 = 9`.
- `dp[0][2][1] = 7`: at price `3` (day 0), buying today gives `-3 + dp[1][2][0] = -3 + 9 = 6`, while waiting gives `dp[1][2][1] = 7` — waiting wins, deferring the first buy to day 1 (price `2`, cheaper).

Unwinding the chosen branches: buy at day 1 (price 2) → sell at day 2 (price 6), profit `4`; then buy at day 4 (price 0) → sell at day 5 (price 3), profit `3`. Total: `4 + 3 = 7`, matching `dp[0][2][1] = 7`.

## Complexity
- Time: O(n·k) for `solveMem`/`solveTab`/`solveSpaceOptimised`, O(2ⁿ) worst case for `solveRec`
- Space: O(n·k) for `solveMem`/`solveTab`, O(k) for `solveSpaceOptimised`, plus O(n) recursion stack depth for the recursive variants

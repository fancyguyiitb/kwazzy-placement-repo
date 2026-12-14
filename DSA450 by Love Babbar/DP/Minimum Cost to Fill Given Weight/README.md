# Minimum Cost to Fill Given Weight

## Problem
`cost[i]` is the cost of a packet of weight `i+1` (1-indexed weight, 0-indexed array), or `-1` if no packet of that weight is available. Any number of packets of any available weight can be bought (repetition allowed). Find the minimum total cost of packets whose weights sum to **exactly** `w`. Return `-1` if it's impossible.

## Approach
State: `solve(idx, w)` = minimum cost to make exactly weight `w` using only packet types with weight `idx+1` and larger (i.e. `cost[idx..n-1]`).

Base cases:
- `w == 0` → `0` (no more weight needed, no more cost).
- `idx >= cost.size()` → `INT_MAX` (ran out of packet types before reaching exactly `w` — impossible via this path).

Transition, at each `(idx, w)` with `w > 0`, two choices:
- **`samePack`** — use one more packet of weight `idx+1` (available only if `cost[idx] != -1` and it actually fits, `idx+1 <= w`): recurse into `solve(idx, w - idx - 1)` and add `cost[idx]`. Note it recurses on the **same** `idx`, not `idx+1` — packets of a given weight can be reused any number of times (unbounded knapsack), so staying at `idx` keeps that option open for the next unit of weight too.
- **`diffPack`** — skip packet type `idx` entirely and move on: `solve(idx + 1, w)`.

```
dp[idx][w] = min(cost[idx] + dp[idx][w - idx - 1],   // reuse this packet type (if it fits and is available)
                  dp[idx + 1][w])                     // stop using this packet type
```

`INT_MAX` is used as the "impossible" sentinel throughout, with an explicit `temp != INT_MAX` check before adding `cost[idx]` to it, to avoid signed-integer overflow from `INT_MAX + cost[idx]`.

`minimumCost()` (the entry point) calls `solveTab(cost, w)` and converts a remaining `INT_MAX` (impossible) into `-1`.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion starting at `solveRec(0, cost, w)` conceptually (though only `solveTab` is actually wired up to `minimumCost`), re-deriving both branches from scratch every call. Exponential time.
2. **`solveMem`** — Top-down memoization with `dp[idx][w]`, initialized to `-1` as the "not yet computed" sentinel (distinct from `INT_MAX`, the "impossible" sentinel). O(n·w) time, O(n·w) space.
3. **`solveTab`** — Bottom-up tabulation, filling `dp[idx][w]` for `idx` from `n-1` down to `0` and `w` from `0` to `w`, so that `dp[idx+1][*]` (needed by `diffPack`) is always already computed by the time row `idx` is filled. This is the version `minimumCost()` actually calls; `solveRec`/`solveMem` are left in the file unused, presumably kept as the earlier steps of the recursion → memoization → tabulation progression.

## Dry run

`cost = [20, 10, 4, 50, 100]` (weight 1→20, weight 2→10, weight 3→4, weight 4→50, weight 5→100), `w = 5`

Full `solveTab` table (`dp[idx][wt]`, `INF` = `INT_MAX` = impossible), filled bottom-up from `idx = 4` to `idx = 0`:

| idx \ wt | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| 5 (base row, no packet types left) | — | INF | INF | INF | INF | INF |
| 4 (weight 5, cost 100) | 0 | INF | INF | INF | INF | **100** |
| 3 (weight 4, cost 50) | 0 | INF | INF | INF | **50** | 100 |
| 2 (weight 3, cost 4) | 0 | INF | INF | **4** | 50 | 100 |
| 1 (weight 2, cost 10) | 0 | INF | 10 | 4 | 20 | **14** |
| 0 (weight 1, cost 20) | 0 | 20 | 10 | 4 | 20 | **14** |

Key transitions for the final answer:
- `dp[2][3] = 4`: weight-3 packet alone (`cost[2] + dp[2][0] = 4 + 0`).
- `dp[1][5] = min(samePack, diffPack) = min(cost[1] + dp[1][3], dp[2][5]) = min(10 + 4, 100) = 14` — one weight-2 packet (cost 10) plus a weight-3 packet, reusing `dp[1][3] = 4`'s own best-known sub-solution (which itself resolved to `dp[2][3] = 4` since no better use of weight-2 packets existed for weight 3).
- `dp[0][5] = min(cost[0] + dp[0][4], dp[1][5]) = min(20 + 20, 14) = 14` — using a weight-1 packet is never better here, so the answer stays at `dp[1][5] = 14`.

`solveTab` returns `dp[0][5] = 14`, and since `14 != INT_MAX`, `minimumCost` returns `14` — achieved by one weight-2 packet (cost 10) plus one weight-3 packet (cost 4).

## Complexity
- Time: O(n·w) for `solveMem`/`solveTab`, O(2ⁿ) worst case for `solveRec`
- Space: O(n·w) for the `dp` table (`solveMem`/`solveTab`), plus O(n) recursion stack depth

## Note
The comments contain a few typos (`NT_MAX` instead of `INT_MAX` on lines 23, 57, 84; `foudn`/`didnt` on lines 46–47, 76–77) — these are comment-only and don't affect compilation, since the actual code correctly uses `INT_MAX`.

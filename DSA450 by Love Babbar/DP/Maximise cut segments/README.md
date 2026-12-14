# Maximise Cut Segments

## Problem
Given a rod (or line segment) of length `n`, and three allowed cut lengths `x`, `y`, `z` (each usable any number of times, in any combination), cut the rod into the **maximum possible number of pieces**, where every piece must have a length of exactly `x`, `y`, or `z`. If the rod's full length can't be exactly used up by any combination of `x`/`y`/`z` cuts, return `0`.

## Approach
State: `solve(currLen)` = maximum number of pieces obtainable from a rod of length `currLen`, or a sentinel meaning "impossible" if no combination of `x`/`y`/`z` sums exactly to `currLen`.

Base cases:
- `currLen == 0` → `0` (nothing left to cut — the empty remainder is a valid, zero-piece solution).
- `currLen < 0` → `INT_MIN` (overshoot — this branch used a cut that's too long for what remained; not a valid path).

Transition: try cutting off a piece of each of the three allowed lengths (only if `currLen` is large enough), and take whichever leaves the best (most-pieces) valid remainder:
```
lenx = 1 + solve(currLen - x)   // only if currLen >= x and the remainder is itself reachable
leny = 1 + solve(currLen - y)   // only if currLen >= y and the remainder is itself reachable
lenz = 1 + solve(currLen - z)   // only if currLen >= z and the remainder is itself reachable
solve(currLen) = max(lenx, leny, lenz)   // INT_MIN if none of the three options are viable
```
`INT_MIN` doubles as both the "invalid/overshoot" base case and the "no viable option reached this length" propagated value — every branch explicitly checks `temp != INT_MIN` before adding `1` to it, so an unreachable sub-length never gets silently treated as a valid `-∞+1` piece count.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion directly on the recurrence above. Exponential time.
2. **`solveMem`** — Top-down memoization with `dp[currLen]`, `-1` sentinel for "not yet computed" (distinct from `INT_MIN`, the "unreachable" result itself).
3. **`solveTab`** — Bottom-up tabulation, filling `dp[i]` for `i` from `1` to `n`, seeded with `dp[0] = 0`. This is the version `maximizeCuts()` (the entry point) actually calls; it's also the only one that converts a final `INT_MIN` result into the public-facing `0` (via `return dp[currLen] == INT_MIN ? 0 : dp[currLen];`) — `solveRec`/`solveMem` would return raw `INT_MIN` for an unreachable length if called directly, since that conversion only happens at `solveTab`'s return statement.

## Dry run

`maximizeCuts(4, 2, 1, 1)` — expected answer `4` (four cuts of length `1`)

`solveTab` fills `dp[0..4]`, `dp[0] = 0`:

| `i` | Check `x=2` | Check `y=1` | Check `z=1` | `dp[i]` |
|---|---|---|---|---|
| 1 | `1 < 2`, skip | `dp[0]=0` → `1+0=1` | `dp[0]=0` → `1+0=1` (no improvement) | 1 |
| 2 | `dp[0]=0` → `1+0=1` | `dp[1]=1` → `1+1=2` | `dp[1]=1` → `2` (no improvement) | 2 |
| 3 | `dp[1]=1` → `1+1=2` | `dp[2]=2` → `1+2=3` | `dp[2]=2` → `3` (no improvement) | 3 |
| 4 | `dp[2]=2` → `1+2=3` | `dp[3]=3` → `1+3=4` | `dp[3]=3` → `4` (no improvement) | **4** |

`dp[4] = 4 != INT_MIN`, so `maximizeCuts` returns `4` — achieved by four cuts of length `1` (since `y` and `z` both equal `1` here, either could supply each cut).

**A second case — unreachable exactly, but partially:** `maximizeCuts(5, 5, 3, 2)` — expected `2` (one cut of `3`, one of `2`).

`dp[0]=0`. `dp[1]`: none of `5,3,2` fit within `1` → stays `INT_MIN` (unreachable). `dp[2]`: `z=2` fits, `dp[0]=0` → `dp[2]=1`. `dp[3]`: `y=3` fits, `dp[0]=0` → `1`; `z=2` fits but needs `dp[1]=INT_MIN` → skipped. `dp[3]=1`. `dp[4]`: `y=3` needs `dp[1]=INT_MIN` → skipped; `z=2` fits, `dp[2]=1` → `dp[4]=2`. `dp[5]`: `x=5` fits, `dp[0]=0` → `1`; `y=3` fits, `dp[2]=1` → `2`; `z=2` fits, `dp[3]=1` → `2` (no improvement). `dp[5] = 2` — matching the expected `3 + 2` split.

## Complexity
- Time: O(n) for `solveMem`/`solveTab` (each length `0..n` computed once, with O(1) — three fixed checks — work per length), O(3ⁿ) worst case for `solveRec`
- Space: O(n) for `dp`, plus O(n) recursion stack depth for the recursive variants

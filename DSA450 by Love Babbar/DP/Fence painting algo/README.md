# Fence Painting Algorithm

## Problem
Given `n` fence posts and `k` available colors, count the number of ways to paint all `n` posts such that **no more than 2 adjacent posts** share the same color (three or more consecutive posts of the same color is not allowed).

## Approach
State: `solve(n)` = number of valid colorings of `n` posts.

Base cases:
- `n == 1` → `k` (a single post has no adjacency constraint at all — any of the `k` colors works).
- `n == 2` → `k + k·(k-1)` (two posts also can't violate the "3 in a row" rule regardless of color choice, so every combination is valid: `k` ways where both posts match, plus `k·(k-1)` ways where they differ — together this equals the unrestricted total `k²`).

Transition, focusing on the relationship between the **last two** posts:
- **Different color** (`diffColor`): the last post differs from post `n-1`. There are `(k-1)` color choices for it (anything but post `n-1`'s color), combined with any valid coloring of the first `n-1` posts: `(k-1) · solve(n-1)`.
- **Same color** (`sameColor`): the last post matches post `n-1`'s color. Since 3 consecutive same-colored posts are forbidden, post `n-1` must then differ from post `n-2` — so this case is really "any valid coloring of the first `n-2` posts, times `(k-1)` choices for what color posts `n-1` and `n` both share (anything but post `n-2`'s color)": `solve(n-2) · (k-1)`.

```
solve(n) = (k-1) · solve(n-1) + (k-1) · solve(n-2)
```

These two cases are mutually exclusive (the last two posts either match or they don't) and cover every possibility, so the counts add directly.

## Implementation

Only a plain recursive version (`solveRec`) is provided — there's no memoized or tabulated counterpart in this file (unlike most of the other DP problems in this repo). Since `solve(n-1)` and `solve(n-2)` overlap heavily across the recursion tree (the same sub-calls get recomputed repeatedly, in the same pattern as naive Fibonacci), this runs in exponential time despite the underlying recurrence itself being a simple O(n) linear one once memoized.

## Dry run

`k = 2`, tracing `n = 1` through `n = 4`:

| `n` | Computation | Result |
|---|---|---|
| 1 | base case: `k` | 2 |
| 2 | base case: `k + k(k-1) = 2 + 2·1` | 4 |
| 3 | `(k-1)·solve(2) + (k-1)·solve(1) = 1·4 + 1·2` | 6 |
| 4 | `(k-1)·solve(3) + (k-1)·solve(2) = 1·6 + 1·4` | **10** |

`countWays(4, 2)` calls `solveRec(4, 2)`:
- `diffColor = (2-1) · solveRec(3, 2)`. Expanding `solveRec(3,2)`: `diffColor = 1 · solveRec(2,2) = 1 · (2 + 2·1) = 4`; `sameColor = solveRec(1,2) · 1 = 2 · 1 = 2`; total `solveRec(3,2) = 4 + 2 = 6`. So `diffColor = 1 · 6 = 6`.
- `sameColor = solveRec(2, 2) · (2-1) = 4 · 1 = 4`.
- `solveRec(4, 2) = 6 + 4 = 10`.

This matches the well-known sequence for `k=2`: `2, 4, 6, 10, 16, ...` (each term the sum of the previous two, exactly like Fibonacci, since `k-1 = 1` here — with larger `k`, the same additive structure holds, just scaled by `(k-1)` each step).

## Complexity
- Time: O(φⁿ) (exponential — same asymptotic shape as naive recursive Fibonacci, since the recursion tree branches into two overlapping calls at every level with no memoization to cut off repeated work)
- Space: O(n) recursion stack depth

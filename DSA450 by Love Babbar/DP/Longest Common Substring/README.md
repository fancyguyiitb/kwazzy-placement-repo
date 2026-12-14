# Longest Common Substring

## Problem
Given two strings `s1` and `s2`, find the length of their longest **common substring** — a contiguous run of characters that appears (as a contiguous run) in both strings. Unlike Longest Common *Subsequence*, characters can't be skipped: the match must be unbroken.

## Approach
State: `solve(i, j)` = length of the common substring that starts **exactly** at `s1[i]` and `s2[j]` and extends forward while characters keep matching (not the longest common substring anywhere in the remaining suffixes — just the one anchored at this exact pair of starting positions).

Base case: `i >= s1.size()` or `j >= s2.size()` → `0` (ran out of characters to extend into).

Transition:
```
if s1[i] == s2[j]:  solve(i, j) = 1 + solve(i + 1, j + 1)   // extend the match by one character
else:                 solve(i, j) = 0                          // no match starting here at all
```

Crucially, the mismatch case returns `0`, **not** `max(solve(i+1,j), solve(i,j+1))` as it would for Longest Common Subsequence — a substring can't have gaps, so if `s1[i] != s2[j]`, no substring starting at exactly `(i, j)` can exist, period. The actual answer isn't `solve(0, 0)` — it's the **maximum** of `solve(i, j)` over *every* starting pair `(i, j)`, since the longest common substring can start anywhere in either string. That's why every implementation here threads through a running `ans` variable, updated with `max(ans, curr)` at every cell, rather than just returning one value from a single call.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion. At each `(i, j)` it computes `curr` (the match length starting exactly here), folds it into `ans`, then makes two further calls, `solveRec(i, j+1)` and `solveRec(i+1, j)`, purely to make sure every other starting pair in the remaining grid also gets visited and folded into `ans`. Without memoization, this revisits the same `(i, j)` pairs repeatedly through different call paths (much like counting paths through a grid), giving exponential blowup.
2. **`solveMem`** — Same shape as `solveRec`, but memoizes `dp[i][j] = curr` (the match length starting at `(i, j)`, not `ans`), so each cell's `curr` is computed once. The two "visit everything" calls (`solveMem(i, j+1)`, `solveMem(i+1, j)`) still run to make sure `ans` sees every cell, but they now hit the memo table instead of recomputing. O(n·m) time.
3. **`solveTab`** — Bottom-up tabulation, filling the same `dp[i][j]` for `i` from `n-1` down to `0` and `j` from `m-1` down to `0` via simple nested loops (no need for the "visit every cell" recursive detour here, since the loops already cover every `(i, j)` directly), updating `ans` as each cell is filled.
4. **`solveSpaceOptimized`** — Same recurrence as `solveTab`, but since `dp[i][*]` only ever depends on row `i+1` (`next`), the full 2D table collapses to two 1D arrays, `curr` and `next`, with `next = curr` copied at the end of each `i` iteration. This is the version `longCommSubstr()` (the entry point) actually calls.

## Dry run

`s1 = "ABCDGH"`, `s2 = "ACDGHR"` (a well-known textbook example; expected answer `4`, from the substring `"CDGH"`)

Full `dp[i][j]` grid (as computed by `solveTab`/`solveSpaceOptimized`; row/column `6` is the base case, all zeros), filled bottom-up:

| i (s1[i]) \\ j | 0 (A) | 1 (C) | 2 (D) | 3 (G) | 4 (H) | 5 (R) |
|---|---|---|---|---|---|---|
| 0 (A) | 1 | 0 | 0 | 0 | 0 | 0 |
| 1 (B) | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 (C) | 0 | **4** | 0 | 0 | 0 | 0 |
| 3 (D) | 0 | 0 | 3 | 0 | 0 | 0 |
| 4 (G) | 0 | 0 | 0 | 2 | 0 | 0 |
| 5 (H) | 0 | 0 | 0 | 0 | 1 | 0 |

Reading the winning diagonal: `dp[2][1] = 4` comes from `s1[2]='C' == s2[1]='C'` → `1 + dp[3][2]`; `dp[3][2] = 3` from `s1[3]='D' == s2[2]='D'` → `1 + dp[4][3]`; `dp[4][3] = 2` from `s1[4]='G' == s2[3]='G'` → `1 + dp[5][4]`; `dp[5][4] = 1` from `s1[5]='H' == s2[4]='H'` → `1 + dp[6][5] = 1 + 0`. Chasing that chain forward gives the characters `C, D, G, H` — the substring `"CDGH"`, length `4`, which is also the maximum value anywhere in the grid, so `ans = 4`.

Note the isolated `dp[0][0] = 1` (from `s1[0]='A' == s2[0]='A'`) never grows past `1`, since `s1[1]='B' != s2[1]='C'` breaks the chain immediately — it's a real but shorter common substring (`"A"`) that the `max(ans, ...)` scan correctly doesn't let overshadow the longer `"CDGH"` match found elsewhere in the grid.

## Complexity
- Time: O(n·m) for `solveMem`/`solveTab`/`solveSpaceOptimized`, where `n = s1.size()`, `m = s2.size()`; exponential (roughly O(2ⁿ⁺ᵐ), similar to counting grid paths) for `solveRec` due to the unmemoized "visit every cell" recursive branching
- Space: O(n·m) for `solveMem`/`solveTab`, O(m) for `solveSpaceOptimized`, plus O(n+m) recursion stack depth for the recursive variants

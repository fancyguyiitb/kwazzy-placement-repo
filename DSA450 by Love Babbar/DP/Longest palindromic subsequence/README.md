# Longest Palindromic Subsequence

## Problem
Given a string `s`, find the length of the longest subsequence of `s` (not necessarily contiguous, but order-preserving) that reads the same forwards and backwards.

## Approach — reduce to Longest Common Subsequence
The file's own comment gives the key insight: **the longest palindromic subsequence (LPS) of `s` equals the longest common subsequence (LCS) of `s` and its reverse, `reverse(s)`.**

Why this works: any subsequence that is common to both `s` and `reverse(s)` picks out the same characters, in the same relative order, from both `s` (read forwards) and `s` (read backwards) — which is precisely what it means for that subsequence to be a palindrome (it reads identically in both directions). Conversely, every palindromic subsequence of `s` is trivially also a subsequence of `reverse(s)`, since reversing a palindrome yields itself. So the two problems are exactly equivalent, and the standard LCS recurrence can be reused unmodified:

State: `solve(i, j)` = length of LCS between `s1[i..]` and `s2[j..]` (`s1 = s`, `s2 = reverse(s)`).

```
if i or j is out of bounds:        solve(i, j) = 0
if s1[i] == s2[j]:                 solve(i, j) = 1 + solve(i + 1, j + 1)   // matched char, extend both
else:                               solve(i, j) = max(solve(i + 1, j), solve(i, j + 1))  // skip one side
```

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion on `(i, j)`. Exponential time.
2. **`solveMem`** — Top-down memoization with `dp[i][j]`, `-1` sentinel for "not yet computed".
3. **`solveTab`** — Bottom-up tabulation, filling `dp[i][j]` for `i, j` from `n-1` down to `0` (row/column `n` stays `0`, the base case). Answer is `dp[0][0]`.
4. **`solveSO`** — Space-optimized tabulation: since `dp[i][*]` only ever depends on row `i+1` (`next`) and earlier entries in row `i` itself (`curr`), the full `n×n` table collapses to two `1D` arrays, `curr` and `next`, with `next = curr` copied at the end of each `i` iteration.

All four compute the same LCS(`s`, `reverse(s)`) value; they differ only in how much of the `dp` table is materialized.

## Dry run

`s = "bbbab"` (classic LeetCode example, expected LPS length `4`, e.g. `"bbbb"`)

`s1 = "bbbab"`, `s2 = reverse(s1) = "babbb"`

`solveTab`'s table (`dp[i][j]`, rows/cols `n=5` are all `0`, the base case), filled bottom-up:

| i (s1[i]) \ j | 0 (b) | 1 (a) | 2 (b) | 3 (b) | 4 (b) |
|---|---|---|---|---|---|
| 4 (b) | 1 | 1 | 1 | 1 | 1 |
| 3 (a) | 2 | 2 | 1 | 1 | 1 |
| 2 (b) | 3 | 2 | 2 | 2 | 1 |
| 1 (b) | 3 | 3 | 3 | 2 | 1 |
| 0 (b) | **4** | 3 | 3 | 2 | 1 |

Reading the match path from `dp[0][0]=4`: `s1[0]='b'` matches `s2[0]='b'` → `1 + dp[1][1]=3`; `dp[1][1]=3` comes from `s1[1]='b'` mismatching `s2[1]='a'`, taking `max(dp[1][2]=3, dp[2][1]=2) = dp[1][2]`; `dp[1][2]=3` comes from `s1[1]='b'` matching `s2[2]='b'` → `1 + dp[2][3]=2`; `dp[2][3]=2` comes from `s1[2]='b'` matching `s2[3]='b'` → `1 + dp[3][4]=1`; `dp[3][4]=1` comes from `s1[3]='a'` mismatching `s2[4]='b'`, taking `dp[4][4]=1`; `dp[4][4]=1` comes from `s1[4]='b'` matching `s2[4]='b'`. Chasing the four matches (`s1[0], s1[1], s1[2], s1[4]`, all `'b'`) gives the palindromic subsequence `"bbbb"`, length `4` — matching `dp[0][0]`.

## Complexity
- Time: O(n²) for `solveMem`/`solveTab`/`solveSO`, O(2ⁿ) worst case for `solveRec`
- Space: O(n²) for `solveMem`/`solveTab`, O(n) for `solveSO`, plus O(n) recursion stack depth for the recursive variants

## Note
`longestPalinSubseq()` (the entry point) does not compile as written: it calls `solveRec(0, 0, s, revS)`, but `revS` is never declared — the lines that would build it (`string revS = s; reverse(revS.begin(), revS.end());`) are commented out on lines 7–8, alongside the `dp` table setup needed for `solveMem`. As it stands, none of `solveMem`, `solveTab`, or `solveSO` are actually reachable from `longestPalinSubseq()`; only the uncommented `solveRec` call is wired up, and even that fails to compile due to the missing `revS`.

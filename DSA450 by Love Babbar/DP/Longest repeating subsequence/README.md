# Longest Repeating Subsequence

## Problem
Given a string `s`, find the length of the longest subsequence that appears **at least twice** in `s`, such that the two occurrences don't reuse the exact same character position for any matched character (each occurrence must use a genuinely different index for every character it contributes, even when the characters themselves are identical).

## Approach — LCS of `s` with itself, minus self-matches

The key insight: this is exactly Longest Common Subsequence (LCS) between `s` and a second copy of `s` — **except** a character is only allowed to "match itself" across the two copies if it comes from **two different indices**. Ordinary LCS(`s`, `s`) would trivially just match every character with itself at the same index, giving `LCS(s,s) = s.length()` — useless. Adding the constraint `i != j` at every match forces each matched pair in the alignment to come from two genuinely distinct positions in the original string, which is precisely what "the same subsequence occurring twice, without reusing a position" means.

State: `solve(i, j)` = length of the longest repeating-subsequence match achievable starting from position `i` in one copy of `s` and position `j` in the other.

Base case: `i >= s.size()` or `j >= s.size()` → `0`.

Transition:
```
if s[i] == s[j] and i != j:   solve(i, j) = 1 + solve(i+1, j+1)   // valid repeated match — advance both
else:                          solve(i, j) = max(solve(i+1, j), solve(i, j+1))   // skip one side, as in ordinary LCS
```

## Implementations (in order of optimization)
1. **`lcsRec`** — Plain recursion directly on `(i, j)`. Exponential time.
2. **`lcsMemo`** — Two overloads: the 4-argument version does top-down memoization with `dp[i][j]`, `-1` sentinel; the 2-argument wrapper (`lcsMemo(string &s)`) allocates the `dp` table and calls `lcsMemo(0, 0, s, dp)`. This wrapper is what `longestRepSubseq()` (the entry point) actually calls. O(n²) time.
3. **`lcsTab`** — Bottom-up tabulation, filling `dp[i][j]` for `i` and `j` both from `n-1` down to `0`, using the same match/mismatch rule. Not called by the entry point, but present as the further-optimized variant.

## Dry run

`s = "axxxy"` (a compact, well-known example; expected answer `2`)

Full `dp[i][j]` grid (as `lcsTab` computes it; row/column `5` is the base case, all zeros), filled bottom-up:

| i (s[i]) \\ j | 0 (a) | 1 (x) | 2 (x) | 3 (x) | 4 (y) |
|---|---|---|---|---|---|
| 0 (a) | 2 | 2 | 2 | 1 | 0 |
| 1 (x) | 2 | 2 | 2 | 1 | 0 |
| 2 (x) | 2 | 2 | 1 | 1 | 0 |
| 3 (x) | 1 | 1 | 1 | 0 | 0 |
| 4 (y) | 0 | 0 | 0 | 0 | 0 |

`dp[0][0] = 2` — reading the key transitions: `dp[2][1] = 2` comes from `s[2]='x' == s[1]='x'` (different indices, `2 != 1`) → `1 + dp[3][2]`; `dp[3][2] = 1` comes from `s[3]='x' == s[2]='x'` (`3 != 2`) → `1 + dp[4][3] = 1 + 0`. So the repeated subsequence `"xx"` is found via the index pairing `(1,2)` matched against `(2,3)` — two different (though overlapping in the underlying string) sets of positions, `1,2` vs `2,3`, satisfying `i != j` at every matched step even though they share the middle `x` at position `2` between the two "copies." `lcsMemo`/`lcsTab` both return `2`, and no repeated subsequence longer than `2` exists in `"axxxy"` (there's only one `a` and one `y`, so neither can repeat, and only three `x`s total, capping how much `"xx...x"` repetition is achievable).

## Complexity
- Time: O(n²) for `lcsMemo`/`lcsTab`, exponential for `lcsRec`
- Space: O(n²) for `lcsMemo`/`lcsTab`'s `dp` table, plus O(n) recursion stack depth for the recursive variants

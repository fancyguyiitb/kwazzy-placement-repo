# Word Break Problem

## Problem
Given a string `s` and a `dictionary` of words, determine whether `s` can be segmented into a sequence of one or more dictionary words (words may be reused any number of times, and every character of `s` must be used).

## Approach
State: `solve(start)` = can `s[start..n-1]` (the suffix of `s` beginning at index `start`) be fully segmented into dictionary words?

Base case: `start >= s.size()` → `true` (the whole string has been consumed — an empty suffix trivially "breaks" successfully).

Transition, at each `start`: try every possible next word boundary `end` from `start` to `n-1`. If `s[start..end]` is a dictionary word **and** the remaining suffix `s[end+1..n-1]` can also be broken (`solve(end + 1)`), then `s[start..n-1]` can be broken — no need to try further values of `end` once one works.

```
dp[start] = OR over all end in [start, n-1] of:
              (s[start..end] is in dictionary) AND dp[end + 1]
```

`find(curr, dictionary)` is a linear helper that checks dictionary membership by scanning the whole list.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion: for each `start`, tries every substring `s[start..end]`, and if it's a dictionary word, recurses into `end + 1`. Exponential time, since the same suffix can be re-explored many times via different word-split choices.
2. **`solveMem`** — Top-down memoization with `dp[start]`, using `-1` as "not yet computed" (distinct from the `0`/`1` truthy results, since `dp` is a `vector<int>` here rather than `vector<bool>`).
3. **`solveTab`** — Bottom-up tabulation, filling `dp[start]` for `start` from `n-1` down to `0`, so that `dp[end+1]` (needed by the transition) is always already computed by the time `dp[start]` is filled. `dp[n]` (the base case) is seeded to `true` before the loop starts. This is the version `wordBreak()` (the entry point) actually calls.

All three share the same O(substring-check) inner loop shape — trying every `end >= start` and checking both dictionary membership and the suffix result — differing only in how (or whether) repeated suffix computations are cached.

## Dry run

`s = "leetcode"` (indices `0..7`), `dictionary = ["leet", "code"]`

`solveTab` fills `dp[0..8]`, seeded with `dp[8] = true` (base case), processing `start` from `7` down to `0`:

| start | substrings tried (`s[start..end]`) | dictionary match? | `dp[start]` |
|---|---|---|---|
| 7 | `"e"` | no | `false` |
| 6 | `"d"`, `"de"` | no | `false` |
| 5 | `"o"`, `"od"`, `"ode"` | no | `false` |
| 4 | `"c"`, `"co"`, `"cod"`, `"code"` | `"code"` ✓, and `dp[8] = true` | `true` |
| 3 | `"t"`, `"tc"`, ..., `"tcode"` | no | `false` |
| 2 | `"e"`, `"et"`, ..., `"etcode"` | no | `false` |
| 1 | `"e"`, `"ee"`, ..., `"eetcode"` | no | `false` |
| 0 | `"l"`, `"le"`, `"lee"`, `"leet"` | `"leet"` ✓, and `dp[4] = true` | `true` |

At `start = 0`, the loop stops as soon as `end = 3` succeeds (`"leet"` is a dictionary word and `dp[4]` is already known `true`), without needing to try longer prefixes like `"leetc"`.

`solveTab` returns `dp[0] = true` — `"leetcode"` breaks into `"leet" + "code"`.

## Complexity
- Time: O(n² · d) for `solveMem`/`solveTab`, where `n = s.size()` and `d` = total dictionary characters scanned per `find()` call (O(n) substring extraction × O(n) end positions × O(d) dictionary scan); O(2ⁿ) worst case for `solveRec`
- Space: O(n) for `dp`, plus O(n) recursion stack depth

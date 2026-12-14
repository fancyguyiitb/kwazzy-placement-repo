# Word Wrap Problem

## Problem
Given an array `arr` where `arr[i]` is the length of the `i`-th word, and a maximum line width `k`, arrange the words into lines (in order, each word going onto the current line or starting a new one) so as to minimize the total "badness" of the layout. A line's cost is the square of its number of unused trailing characters (`remaining²`); the very last line is **not** charged this cost (a ragged final line is fine — this is the standard convention for this problem, since there's nothing to justify against). A single space is required between consecutive words on the same line.

## Approach
State: `solve(idx, spacesUsed)` = minimum total cost to lay out words `idx..n-1`, given that the line currently being built has already used `spacesUsed` characters (`0` means the current line is empty — starting fresh).

Base case: `idx >= arr.size()` → `0`. Reaching the end of the words means the line currently open is the **last** line, whose cost is never charged — this is exactly how the "last line is free" rule gets enforced, simply by never adding a penalty at this base case.

Transition, at each `(idx, spacesUsed)`, two choices:
- **`sameLine`** — add word `idx` onto the current line. Its new width is `arr[idx]` if the line was empty, or `spacesUsed + 1 + arr[idx]` (the `+1` for the separating space) otherwise. Only valid if that new width still fits (`newSpace <= k`); if so, `sameLine = solve(idx + 1, newSpace)` — no cost is paid yet, since the line hasn't been closed off.
- **`nextLine`** — close the current line here (only possible if it's non-empty, `spacesUsed > 0`) and start a fresh line with word `idx`. Pay `remaining² = (k - spacesUsed)²` for the line being closed, then `nextLine = remaining² + solve(idx + 1, arr[idx])` (the new line now holds just word `idx`).

```
dp[idx][spacesUsed] = min(sameLine, nextLine)
```

The entry point calls `solve(0, 0)` — start at word `0` with an empty line.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion on `(idx, spacesUsed)`. Exponential time.
2. **`solveMem`** — Top-down memoization with `dp[idx][spacesUsed]`, `-1` sentinel for "not yet computed". O(n·k) time.
3. **`solveTab`** — Bottom-up tabulation, filling `dp[idx][spacesUsed]` for `idx` from `n-1` down to `0`, initialized to `0` everywhere (so the un-visited base row `idx = n` is already correctly `0` for every `spacesUsed`, matching the base case exactly — no extra work needed). This is the version `solveWordWrap()` (the entry point) actually calls.

## Dry run

`arr = [3, 2, 2, 5]`, `k = 6`

Full `solveTab` table (`dp[idx][spacesUsed]`), filled bottom-up from `idx = 3` to `idx = 0`, `spacesUsed = 0..6`:

| idx (word len) \\ spacesUsed | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| 4 (base, no words left) | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 3 (len 5) | 0 | 25 | 16 | 9 | 4 | 1 | 0 |
| 2 (len 2) | 16 | 4 | 1 | 0 | 20 | 17 | 16 |
| 1 (len 2) | 1 | 20 | 17 | 10 | 5 | 2 | 1 |
| 0 (len 3) | **10** | 2 | 1 | 19 | 14 | 11 | 10 |

Tracing the winning path from `dp[0][0] = 10`:
- `dp[0][0]`: line is empty, word `0` (len 3) fits (`newSpace = 3 <= 6`) → `sameLine = dp[1][3] = 10` (only option, since an empty line can't be "closed").
- `dp[1][3]`: line already holds word `0` (3 chars used). `sameLine`: adding word `1` gives `newSpace = 3+1+2=6 <= 6` → `dp[2][6] = 16`. `nextLine`: close this line now (`remaining = 6-3=3`, cost `9`) and start fresh with word `1` → `9 + dp[2][2] = 9 + 1 = 10`. `min(16, 10) = 10` — **closing the line wins**: line `1` ends up being just `{word 0}`, costing `9`.
- `dp[2][2]`: line now holds word `1` (2 chars). `sameLine`: adding word `2` gives `newSpace=2+1+2=5<=6` → `dp[3][5]=1`. `nextLine`: close now (`remaining=6-2=4`, cost `16`) + `dp[3][2]=16` → `32`. `min(1,32)=1` — **staying on the same line wins**: word `2` joins word `1`.
- `dp[3][5]`: line holds `{word 1, word 2}` (5 chars). `sameLine`: adding word `3` (len 5) gives `newSpace=5+1+5=11>6`, doesn't fit → skipped. `nextLine`: close now (`remaining=6-5=1`, cost `1`) + `dp[4][5]=0` → `1`. Only option: close the line `{word 1, word 2}`, costing `1`, and start the last line with word `3` alone.
- `dp[4][5] = 0`: base case — word `3` is the last (and only) word on the final line, which is never charged.

Optimal layout: **line 1 = `{word 0}`** (cost `(6-3)² = 9`), **line 2 = `{word 1, word 2}`** (cost `(6-5)² = 1`), **line 3 = `{word 3}`** (last line, free). Total: `9 + 1 + 0 = 10`, matching `dp[0][0]`.

## Complexity
- Time: O(n·k) for `solveMem`/`solveTab`, O(2ⁿ) worst case for `solveRec`
- Space: O(n·k) for `solveMem`/`solveTab`, plus O(n) recursion stack depth for the recursive variants

## Note
If a single word's length exceeds `k` (`arr[idx] > k`), then at `spacesUsed = 0` for that word neither branch is viable — `sameLine` fails because `newSpace = arr[idx] > k`, and `nextLine` requires `spacesUsed > 0` (never true for a fresh line) — so `dp[idx][0]` is left at `min(INT_MAX, INT_MAX) = INT_MAX`, which then silently propagates through subsequent `+ dp[...]` additions (risking signed-integer overflow) rather than surfacing as a clear "impossible" result. This implementation assumes every word fits within `k` on its own, which is the standard assumption for this problem but isn't explicitly checked or guarded against.

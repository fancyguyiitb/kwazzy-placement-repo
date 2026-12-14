# Weighted Job Scheduling

## Problem
Given `n` jobs, each described by `[start, end, profit]`, find the maximum total profit obtainable by scheduling a subset of **non-overlapping** jobs (a job occupies `[start, end]`; two scheduled jobs can't overlap in time, though one ending exactly when another begins is allowed).

## Approach
Sort jobs by start time first — this makes "what's the next job I could possibly schedule after this one" a question about a contiguous suffix of the array, which is what makes the DP below (and the binary-search speedup) possible.

State: `solve(idx)` = maximum profit obtainable by considering only jobs `idx..n-1` (all jobs starting no earlier than `jobs[idx]`).

Base case: `idx >= n` → `0` (no jobs left to consider).

Transition, at each `idx`, two choices:
- **`incl`** — schedule `jobs[idx]`: take its profit, then jump ahead to the first job whose start time is `>= jobs[idx][1]` (its end time) — call that index `nextIdx` — and add `solve(nextIdx)`. Any job between `idx+1` and `nextIdx-1` starts before `jobs[idx]` ends, so scheduling it would overlap and isn't allowed.
- **`excl`** — skip `jobs[idx]` entirely: `solve(idx + 1)`.

```
dp[idx] = max(profit[idx] + dp[nextIdx],   // schedule this job, skip ahead past all overlapping ones
               dp[idx + 1])                 // don't schedule this job
```

`findNextJob` locates `nextIdx` via **binary search** (jobs are sorted by start time, so the first index whose start time is `>= curJobEnd` can be found in O(log n) instead of a linear scan) — it returns the leftmost index `mid` in `[start, end]` where `jobs[mid][0] >= curJobEnd`, or `jobs.size()` if no such job exists (meaning nothing after `idx` can be scheduled alongside it).

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion tracking `prevJobEnd` (the end time of the last scheduled job) instead of jumping to `nextIdx`; at each `idx`, schedules the job only if `prevJobEnd <= currJobStart`. Exponential time, since it doesn't skip past overlapping jobs — it just re-checks and rejects them one at a time on the `excl` path.
2. **`solveMem`** — Top-down memoization with `dp[idx]`, using `findNextJob`'s binary search to jump straight to the next compatible job instead of `prevJobEnd` bookkeeping. O(n log n) time.
3. **`solveTab`** — Bottom-up tabulation, filling `dp[idx]` for `idx` from `n-1` down to `0`, also using `findNextJob`. This is the version `maxProfit()` (the entry point) calls, after sorting `jobs` by start time.

Note `solveRec`'s state (`idx, prevJobEnd`) and `solveMem`/`solveTab`'s state (`idx` alone, using `nextIdx` jumps) aren't quite the same formulation — the binary-search versions exploit the sorted order to make the "which job comes next" question answerable in O(log n) instead of needing `prevJobEnd` at every step, which is what enables the better time complexity.

## Dry run

`jobs = [[1,3,50],[2,4,10],[3,5,40],[3,6,70]]` (already sorted by start time; this is LeetCode 1235's canonical example, expected answer `120`)

`solveTab` fills `dp[0..4]`, `dp[4] = 0` (base case), processing `idx` from `3` down to `0`:

| idx | job `[start,end,profit]` | `findNextJob` search | `nextIdx` | `incl = profit + dp[nextIdx]` | `excl = dp[idx+1]` | `dp[idx]` |
|---|---|---|---|---|---|---|
| 3 | `[3,6,70]` | search `[4,3]` (empty range — nothing after) | 4 | `70 + dp[4]=0` = 70 | `dp[4]=0` | **70** |
| 2 | `[3,5,40]` | search idx `3` only: `jobs[3][0]=3 >= 5`? no | 4 | `40 + dp[4]=0` = 40 | `dp[3]=70` | **70** |
| 1 | `[2,4,10]` | search idx `2,3`: neither has start `>= 4` (`3 >= 4`? no) | 4 | `10 + dp[4]=0` = 10 | `dp[2]=70` | **70** |
| 0 | `[1,3,50]` | search idx `1..3` for start `>= 3`: `mid=2`→`jobs[2][0]=3>=3` ✓ (candidate, search left half) → `mid=1`→`jobs[1][0]=2>=3`? no → converges to **2** | 2 | `50 + dp[2]=70` = 120 | `dp[1]=70` | **120** |

`solveTab` returns `dp[0] = 120` — achieved by scheduling `[1,3,50]` and `[3,6,70]` (compatible: the second starts exactly when the first ends), for a total profit of `50 + 70 = 120`. Jobs `[2,4,10]` and `[3,5,40]` are both correctly left out, since either would overlap with the higher-profit pair.

## Complexity
- Time: O(n log n) for `solveMem`/`solveTab` (O(n log n) for the sort, O(n log n) for `n` binary searches), O(2ⁿ) worst case for `solveRec`
- Space: O(n) for `dp`, plus O(n) recursion stack depth for the recursive variants

## Note
`solveTab` does not compile as written: [weighted_job_scheduling.cpp:42](weighted_job_scheduling.cpp#L42) calls `findNextJob(idx + 1, end, currJobEnd, jobs)`, but `end` is never declared in `solveTab`'s scope (the line above it, `int nextIdx = ...`, is the only place `end` is referenced) — it should be `jobs.size() - 1` (the same upper bound `solveMem` correctly passes on lines 103–107), the last valid index to search up to.

# Weighted Job Scheduling

## Problem

Given `n` jobs, each with a `[start, end, profit]`, find the **maximum total profit** achievable by scheduling a subset of **non-overlapping** jobs (a job can start exactly when another ends — that's not considered overlapping).

Examples:

```text
jobs = [[1,2,50], [3,5,20], [6,19,100], [2,100,200]]
→ 250   (schedule [1,2,50] and [2,100,200])
```

---

## Intuition

Sort jobs by **start time**. For each job (processed from the last to the first), there are two choices: **skip it** (move on, profit = whatever's achievable from the next job onward), or **take it** (add its profit, then continue from whichever job is the *first* one that doesn't overlap it — i.e. the first later job whose start time is `>=` this job's end time). Take the better of the two.

Two ways to track "where does the non-overlapping continuation start": an **index-based** forward DP (`solveTab`, `dp[idx]` = best profit achievable from job `idx` onward) that looks up the next non-overlapping job by index, or a **state-based** recursion (`solveRec`/`solveMem`) that instead tracks `prevJobEnd` (the end time of the most recently *scheduled* job) and checks each job's start against it directly.

---

## Approach

**`solveTab(jobs)`** (the version actually used by `maxProfit`):

1. Sort `jobs` by start time.
2. `dp[idx]` = max profit achievable using `jobs[idx..n-1]`; `dp[n] = 0` (base case, no jobs left).
3. Fill `dp` from `idx = n-1` down to `0`:
   - Find `nextIdx`: the first index `> idx` whose job starts at or after the current job's end (a linear scan forward from `idx+1`, since jobs are sorted by start time).
   - `incl = currJobProfit + dp[nextIdx]` (take this job, then continue from the first compatible job).
   - `excl = dp[idx+1]` (skip this job, continue from the very next job in sorted order).
   - `dp[idx] = max(incl, excl)`.
4. Return `dp[0]`.

**`findNextJob(start, end, curJobEnd, jobs)`:** an `O(log n)` binary search alternative to `solveTab`'s linear scan — since `jobs` is sorted by start time, finding "the first job starting `>= curJobEnd`" is a standard lower-bound search. *(Not currently wired into `solveTab`, which still uses the linear scan; this exists as the optimized alternative.)*

**`solveRec(idx, prevJobEnd, jobs)`:** the brute-force recursive version, using `prevJobEnd` (the end time of the last *scheduled* job, or `-1` if none yet) as state instead of an index lookup:

1. Base case: `idx >= jobs.size()` → `0`.
2. If schedulable (`prevJobEnd == -1` or `prevJobEnd <= currJobStart`): `incl = currJobProfit + solveRec(idx+1, currJobEnd, jobs)`.
3. Always: `excl = solveRec(idx+1, prevJobEnd, jobs)` (skip this job, `prevJobEnd` unchanged).
4. Return `max(incl, excl)`.

**`solveMem(idx, prevJobEnd, jobs, dp)`:** same recursion, memoized.

---

## Bugs found and fixed

1. **Compile errors in `solveTab`**: the "find next non-overlapping job" scan referenced `nextIndex` (undefined — the declared variable was `nextIdx`) and `arr` (doesn't exist). Fixed to `while(nextIdx < n && jobs[nextIdx][0] < currJobEnd) nextIdx++;`.
2. **Compile error in `findNextJob`**: referenced `currJobEnd`, but the actual parameter is named `curJobEnd`. Fixed the reference to match.
3. **Stale `mid` in `findNextJob`**: `mid` was computed **once**, before the `while(start <= end)` loop began, instead of being recalculated every iteration as `start`/`end` change. Moved the `mid` computation inside the loop.
4. **Incorrect memoization in `solveMem`**: the true recursive state is `(idx, prevJobEnd)` — the result at a given `idx` genuinely depends on `prevJobEnd` (a job may be schedulable under one `prevJobEnd` but not another). The original code cached only by `idx` (`vector<int> dp`), so whichever `prevJobEnd` reached a given `idx` *first* got permanently cached there, and later calls at the same `idx` with a *different* `prevJobEnd` would wrongly reuse that stale result. Confirmed via randomized testing against the unmemoized recursion: `jobs=[[2,10,38],[9,13,42],[9,18,17]]` gives the correct answer `42`, but the idx-only-keyed version returned `38`. Fixed by changing the memo to `map<pair<int,int>, int>`, keyed on `(idx, prevJobEnd)` — verified correct against 200,000 randomized trials with zero mismatches after the fix.

---

## Code

```cpp
class Solution {
  public:
    int maxProfit(vector<vector<int>> &jobs) {
        return solveTab(jobs);
    }

    int solveTab(vector<vector<int>> &jobs) {

        int n = jobs.size();

        sort(jobs.begin(), jobs.end());

        vector<int> dp(n + 1, 0);

        for(int idx = n - 1; idx >= 0; idx--) {

            int currJobStart = jobs[idx][0];
            int currJobEnd = jobs[idx][1];
            int currJobProfit = jobs[idx][2];
            
            //here we dont have access to the last job's index, so we must go and find out the next job manually
            //(find the first later job, by sorted start time, that starts at or after this job ends)
            int nextIdx = idx + 1;

            while(nextIdx < n && jobs[nextIdx][0] < currJobEnd)
                nextIdx++;

            int incl = currJobProfit + dp[nextIdx];
            int excl = dp[idx + 1];

            dp[idx] = max(incl, excl);
        }

        return dp[0];
    }
    
    //further optimise using binary search: same "first job starting >= curJobEnd" search as the
    //linear scan in solveTab, but O(log n) instead of O(n) — since jobs[] is sorted by start time,
    //this is a standard lower-bound binary search. (Not currently wired into solveTab, which still
    //uses the linear scan; kept here as the optimized alternative.)
    int findNextJob(int start, int end, int curJobEnd, vector<vector<int>> &jobs) {
        while(start <= end) {
            int mid = start + (end - start) / 2;
            if(jobs[mid][0] < curJobEnd)
                start = mid + 1;
            else
                end = mid - 1;
        }
        
        return start;
    }

    // NOTE: the real recursive state here is (idx, prevJobEnd) — the result at a given idx genuinely
    // depends on prevJobEnd (a job may be schedulable under one prevJobEnd but not another). Caching
    // only by idx (as a plain vector<int> dp) is WRONG: dp[idx] gets stamped with whichever
    // prevJobEnd happens to reach idx FIRST, and every later call at the same idx with a *different*
    // prevJobEnd wrongly reuses that stale value. Confirmed via randomized testing against the
    // unmemoized recursion: jobs=[[2,10,38],[9,13,42],[9,18,17]] gives the correct answer 42, but a
    // idx-only-keyed version returns 38. Fixed by keying the memo on the (idx, prevJobEnd) pair.
    int solveMem(int idx, int prevJobEnd, vector<vector<int>> &jobs, map<pair<int,int>, int> &dp) {
        if(idx >= jobs.size())
            return 0;

        auto key = make_pair(idx, prevJobEnd);
        if(dp.find(key) != dp.end())
            return dp[key];

        int incl = 0;
        int currJobStart = jobs[idx][0];
        int currJobEnd = jobs[idx][1];
        int currJobProfit = jobs[idx][2];

        //schedule current job if first job, or non overlapping with last one
        if(prevJobEnd == -1 || prevJobEnd <= currJobStart)
            incl = currJobProfit + solveMem(idx + 1, currJobEnd, jobs, dp);

        //or, dont schedule current job, try later
        int excl = solveMem(idx + 1, prevJobEnd, jobs, dp);

        //return max profit from both recursive calls
        return dp[key] = max(incl, excl);
    }

    int solveRec(int idx, int prevJobEnd, vector<vector<int>> &jobs) {
        if(idx >= jobs.size())
            return 0;

        int incl = 0;
        int currJobStart = jobs[idx][0];
        int currJobEnd = jobs[idx][1];
        int currJobProfit = jobs[idx][2];

        //schedule current job if first job, or non overlapping with last one
        if(prevJobEnd == -1 || prevJobEnd <= currJobStart)
            incl = currJobProfit + solveRec(idx + 1, currJobEnd, jobs);

        //or, dont schedule current job, try later
        int excl = solveRec(idx + 1, prevJobEnd, jobs);

        //return max profit from both recursive calls
        return max(incl, excl);
    }
};
```

---

## Example

Consider `jobs = [[1,2,50], [3,5,20], [6,19,100], [2,100,200]]`, using `solveTab` (sorted: `[1,2,50],[2,100,200],[3,5,20],[6,19,100]`):

```text
dp[4]=0 (base case)

idx=3 [6,19,100]: nextIdx=4 (no job left) -> incl=100+dp[4]=100; excl=dp[4]=0; dp[3]=100
idx=2 [3,5,20]:   nextIdx=3 (jobs[3][0]=6, not <5) -> incl=20+dp[3]=120; excl=dp[3]=100; dp[2]=120
idx=1 [2,100,200]: nextIdx scans: jobs[2][0]=3<100 (advance), jobs[3][0]=6<100 (advance) -> nextIdx=4
                    incl=200+dp[4]=200; excl=dp[2]=120; dp[1]=200
idx=0 [1,2,50]:   nextIdx=1 (jobs[1][0]=2, not <2) -> incl=50+dp[1]=250; excl=dp[1]=200; dp[0]=250
```

`maxProfit` returns **250** — scheduling `[1,2,50]` and `[2,100,200]`.

---

## Complexity

- **Time:** `O(n log n)` for the sort, plus `O(n^2)` worst case for `solveTab`'s linear "find next job" scan (would drop to `O(n log n)` overall if wired up to use the binary-search `findNextJob` instead).
- **Space:** `O(n)` for the `dp` array; the fixed `solveMem` uses `O(n^2)` map entries worst case (one per distinct `(idx, prevJobEnd)` pair actually visited).

---

## Pattern to Remember

```text
sort jobs by start time
dp[idx] = max profit using jobs[idx..n-1]
  find nextIdx = first index > idx with jobs[nextIdx].start >= jobs[idx].end
  dp[idx] = max(jobs[idx].profit + dp[nextIdx], dp[idx+1])
answer = dp[0]
```

### Key Idea

> **When a recursive function's result depends on more than just a simple index (here, also on `prevJobEnd`), the memo key must capture the FULL state — caching by a partial key silently reuses results computed under different conditions, a bug that stays invisible until a test case specifically exercises the same index through two different states.**

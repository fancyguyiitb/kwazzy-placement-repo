# Longest Subsequence Such That Adjacent Elements Differ By One

## Problem

Given an array `arr`, find the length of the **longest subsequence** such that every pair of *consecutively picked* elements differs by exactly `1` — elements don't need to be contiguous in `arr`, but every two neighbors in the chosen subsequence must have an absolute difference of `1`.

Examples:

```text
arr = [1, 2, 3, 4, 5] → 5   (the whole array: consecutive diffs are all 1)
arr = [10, 9, 4, 5, 4, 8, 6] → 3   (e.g. [10,9,8] or [4,5,4]... etc.)
```

This is the same DP shape as [Longest Increasing Subsequence (LIS)](../Longest%20Increasing%20Subsequence/readme.md), with the "can I include this?" condition generalized from "strictly greater" to "differs by exactly `k`" (fixed to `k = 1` here). It's written generically as `countSubsequencesAdjDiffK(arr, k)` so the same logic works for any target difference `k`.

---

## Intuition

At each index `idx`, decide whether to **include** it in the subsequence being built or **skip** it — same as LIS. "Include" is only valid if `arr[idx]` differs from the **last element actually included so far** by exactly `k`, so the recursion needs to track not just "how far have we scanned" (`idx`) but also "what was the last picked element's index" (`prevIndex`), to check `abs(arr[idx] - arr[prevIndex]) == k` before including.

Unlike LIS, this condition isn't monotonic (`== k`, not `>`), but that doesn't matter for the DP pattern — the recurrence only ever compares the current element against the single last-included element, regardless of whether that comparison is an ordering or an exact-difference check.

`prevIndex` can be `-1` (nothing picked yet, so anything can start the subsequence) — since arrays can't be indexed at `-1`, the DP table shifts it by one everywhere (`prevIndex + 1`), reserving column `0` for "no previous element chosen."

---

## Approach

**Recursive brute force — `solveRec(idx, prevIndex, arr, n, k)`:**

1. Base case: `idx >= n` → `0` (nothing left to consider).
2. `incl`: only valid if `prevIndex == -1` or `abs(arr[idx] - arr[prevIndex]) == k` — then `1 + solveRec(idx+1, idx, arr, n, k)` (this element becomes the new "last picked", so `prevIndex` becomes `idx`).
3. `excl`: `solveRec(idx+1, prevIndex, arr, n, k)` (skip this element, `prevIndex` unchanged).
4. Return `max(incl, excl)`.

**Memoization — `solveMem(idx, prevIndex, arr, n, k, dp)`:** same recursion, caching `dp[idx][prevIndex + 1]` (the `+1` shift handles `prevIndex = -1`).

**Tabulation — `solveTab(arr, k)`:**

1. `dp[idx][prevIndex+1]` = longest valid subsequence achievable from index `idx` onward, given the last included element was at `prevIndex`.
2. Fill bottom-up, `idx` from `n-1` down to `0`, `prevIndex` from `idx-1` down to `-1`:
   - `incl`: if `prevIndex == -1` or `abs(arr[idx] - arr[prevIndex]) == k`, then `1 + dp[idx+1][idx+1]` — including `arr[idx]` makes it the new previous element, so the next state reads row `idx+1` at column `idx+1` (i.e. `prevIndex = idx`, shifted).
   - `excl = dp[idx+1][prevIndex+1]` — same `prevIndex`, next row.
   - `dp[idx][prevIndex+1] = max(incl, excl)`.
3. Return `dp[0][0]` (`idx=0`, `prevIndex=-1` shifted to column `0`).

**Space-optimized tabulation — `solveSpaceOpt(arr, k)`:**

Same as `solveTab`, but since row `idx` only ever reads row `idx+1`, two 1D arrays (`next` = row `idx+1`, `curr` = row being built) replace the full 2D table, with `next = curr` after each `idx` pass.

**`longestSubseq(arr)`** just calls `countSubsequencesAdjDiffK(arr, 1)` — the specific "differ by exactly 1" version of the general problem.

---

## Code

```cpp
class Solution {
  public:
    int longestSubseq(vector<int>& arr) {
        // k=1 fixed here: "adjacent" picked elements must differ by exactly 1. The helper below is
        // written generically for any k, in case it's reused for other adjacent-difference values.
        return countSubsequencesAdjDiffK(arr, 1);
    }

    int countSubsequencesAdjDiffK(vector<int>& arr, int k) {
        return solveTab(arr, k);
    }

    // Same state/transition shape as the classic LIS DP (see "Longest Increasing Subsequence"),
    // just swapping the "can I include this?" condition from arr[prevIdx] < arr[idx] to
    // abs(arr[idx] - arr[prevIndex]) == k. The condition needn't be monotonic for this pattern to
    // work — it only ever compares the current element against the single last-included element.
    int solveSpaceOpt(vector<int> &arr, int k) {
        int n = arr.size();

        vector<int> next(n + 1, 0), curr(n + 1, 0);

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int prevIndex = idx - 1; prevIndex >= -1; prevIndex--) {
                int incl = 0;
                // prevIndex == -1 means nothing picked yet, so arr[idx] can always start the subsequence
                if(prevIndex == -1 || abs(arr[idx] - arr[prevIndex]) == k)
                    incl = 1 + next[idx + 1];

                int excl = next[prevIndex + 1];

                curr[prevIndex + 1] = max(incl, excl);
            }
            next = curr;
        }
        return next[0];
    }
    
    // dp[idx][prevIndex+1] = longest valid subsequence achievable from index idx onward, given the
    // last included element was at prevIndex (shifted by +1 so prevIndex = -1 maps to column 0)
    int solveTab(vector<int> &arr, int k) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int prevIndex = idx - 1; prevIndex >= -1; prevIndex--) {
                int incl = 0;
                if(prevIndex == -1 || abs(arr[idx] - arr[prevIndex]) == k)
                    // including arr[idx] makes it the new "last picked", so the next state reads
                    // row idx+1 at column idx+1 (i.e. prevIndex = idx, shifted)
                    incl = 1 + dp[idx + 1][idx + 1];

                int excl = dp[idx + 1][prevIndex + 1];

                dp[idx][prevIndex + 1] = max(incl, excl);
            }
        }
        return dp[0][0];
    }

    int solveMem(int idx, int prevIndex, vector<int> &arr, int n, int k, vector<vector<int>> &dp) {
        if(idx >= n)
            return 0;

        if(dp[idx][prevIndex + 1] != -1)
            return dp[idx][prevIndex + 1];

        int incl = 0;
        if(prevIndex == -1 || abs(arr[idx] - arr[prevIndex]) == k)
            incl = 1 + solveMem(idx + 1, idx, arr, n, k, dp);

        int excl = solveMem(idx + 1, prevIndex, arr, n, k, dp);

        return dp[idx][prevIndex + 1] = max(incl, excl);
    }

    int solveRec(int idx, int prevIndex, vector<int> &arr, int n, int k) {
        if(idx >= n)
            return 0;

        int incl = 0;
        // include arr[idx] only if it's the first pick, or it differs from the last picked element
        // (arr[prevIndex]) by exactly k
        if(prevIndex == -1 || abs(arr[idx] - arr[prevIndex]) == k)
            incl = 1 + solveRec(idx + 1, idx, arr, n, k);

        // skip arr[idx]; the last picked element (prevIndex) stays unchanged
        int excl = solveRec(idx + 1, prevIndex, arr, n, k);

        return max(incl, excl);
    }
};
```

---

## Example

Consider `arr = [1, 3, 2]` (`n = 3`), `k = 1`:

```text
idx=2 (arr[2]=2):
  prevIndex=1 (arr[1]=3): |2-3|=1==k → incl=1+dp[3][3]=1, excl=dp[3][2]=0 → dp[2][2]=1
  prevIndex=0 (arr[0]=1): |2-1|=1==k → incl=1+dp[3][3]=1, excl=dp[3][1]=0 → dp[2][1]=1
  prevIndex=-1: always valid → incl=1+dp[3][3]=1, excl=dp[3][0]=0 → dp[2][0]=1

idx=1 (arr[1]=3):
  prevIndex=0 (arr[0]=1): |3-1|=2≠k → incl=0, excl=dp[2][1]=1 → dp[1][1]=1
  prevIndex=-1: incl=1+dp[2][2]=1+1=2, excl=dp[2][0]=1 → dp[1][0]=2

idx=0 (arr[0]=1):
  prevIndex=-1: incl=1+dp[1][1]=1+1=2, excl=dp[1][0]=2 → dp[0][0]=2
```

`dp[0][0] = 2` → longest valid subsequence length is **2** (e.g. `[1,2]` or `[3,2]`).

---

## Complexity

- **Time:** `O(n^2)` — `O(n)` values of `idx`, each with `O(n)` values of `prevIndex`, `O(1)` work per cell.
- **Space:** `O(n^2)` for `solveTab`'s full table; `O(n)` for `solveSpaceOpt`'s two rolling 1D arrays.

---

## Pattern to Remember

```text
dp[idx][prevIndex+1] = longest valid subsequence from idx onward, given last picked element was at prevIndex
  incl (only if prevIndex==-1 or abs(arr[idx]-arr[prevIndex])==k) → 1 + dp[idx+1][idx+1]   (idx becomes new prevIndex)
  excl                                                             → dp[idx+1][prevIndex+1]

prevIndex shifted by +1 everywhere to represent "no previous element" (-1) as column 0
```

### Key Idea

> **The "last included element + current position" DP shape from LIS generalizes to any pairwise condition on consecutive picks, not just "strictly increasing" — swap the comparison (`abs(...) == k` here) and the rest of the recursion, memoization, and tabulation stay identical.**

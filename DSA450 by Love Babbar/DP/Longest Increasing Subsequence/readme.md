# Longest Increasing Subsequence (LIS)

## Problem

Given an array `arr`, find the length of the **longest strictly increasing subsequence** — elements don't need to be contiguous, but must appear in increasing order and in their original relative order.

Examples:

```text
arr = [10, 9, 2, 5, 3, 7, 101, 18] → 4   ([2,3,7,101] or [2,3,7,18])
arr = [0, 1, 0, 3, 2, 3]           → 4   ([0,1,2,3])
```

---

## Intuition

At each index `idx`, decide whether to **include** it in the subsequence being built or **skip** it. But "include" is only valid if `arr[idx]` is greater than the **last element actually included so far** — so the recursion needs to remember not just "how far have we scanned" (`idx`) but also "what was the last picked value's index" (`prevIdx`), to check `arr[prevIdx] < arr[idx]` before including.

`prevIdx` can be `-1` (nothing picked yet, so anything can start the subsequence) — since arrays can't be indexed at `-1`, the DP table shifts it by one everywhere (`prevIdx + 1`), reserving column `0` for "no previous element chosen."

---

## Approach

**Recursive brute force — `solveRec(idx, prevIdx, arr)`:**

1. Base case: `idx >= arr.size()` → `0` (nothing left to consider).
2. `incl`: only valid if `prevIdx == -1` or `arr[prevIdx] < arr[idx]` — then `1 + solveRec(idx+1, idx, arr)` (this element becomes the new "last picked", so `prevIdx` becomes `idx`).
3. `excl`: `solveRec(idx+1, prevIdx, arr)` (skip this element, `prevIdx` unchanged).
4. Return `max(incl, excl)`.

**Memoization — `solveMem(idx, prevIdx, arr, dp)`:** same recursion, caching `dp[idx][prevIdx + 1]` (the `+1` shift handles `prevIdx = -1`).

**Tabulation — `solveTab(arr)`:**

1. `dp[idx][prevIdx+1]` = LIS length achievable from index `idx` onward, given the last included element was at `prevIdx`.
2. Fill bottom-up, `idx` from `n-1` down to `0`, `prevIdx` from `idx-1` down to `-1`:
   - `incl`: if `prevIdx == -1` or `arr[prevIdx] < arr[idx]`, then `1 + dp[idx+1][idx+1]` — including `arr[idx]` makes it the new previous element, so the next state reads row `idx+1` at column `idx+1` (i.e. `prevIdx = idx`, shifted).
   - `excl = dp[idx+1][prevIdx+1]` — same `prevIdx`, next row.
   - `dp[idx][prevIdx+1] = max(incl, excl)`.
3. Return `dp[0][0]` (`idx=0`, `prevIdx=-1` shifted to column `0`).

**Space-optimized tabulation — `solveSpaceOptimised(arr)`:**

Same as `solveTab`, but since row `idx` only ever reads row `idx+1`, two 1D arrays (`next` = row `idx+1`, `curr` = row being built) replace the full 2D table, with `next = curr` after each `idx` pass.

---

## Code

```cpp
class Solution {
  public:
    int lis(vector<int>& arr) {
        // since -1 is an invalid index, we use prevIndex + 1 in the dp array
        return solveTab(arr);
    }

    int solveSpaceOptimised(vector<int>& arr) {
        int n = arr.size();
        vector<int> next(n + 1, 0), curr(n + 1, 0);

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int prevIdx = idx - 1; prevIdx >= -1; prevIdx--) {
                int incl = 0;
                if(prevIdx == -1 || arr[prevIdx] < arr[idx])
                    incl = 1 + next[idx + 1];

                int excl = next[prevIdx + 1];

                curr[prevIdx + 1] = max(incl, excl);
            }
            next = curr;
        }

        return next[0];
    }

    int solveTab(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int prevIdx = idx - 1; prevIdx >= -1; prevIdx--) {
                int incl = 0;
                if(prevIdx == -1 || arr[prevIdx] < arr[idx])
                    incl = 1 + dp[idx + 1][idx + 1];

                int excl = dp[idx + 1][prevIdx + 1];

                dp[idx][prevIdx + 1] = max(incl, excl);
            }
        }

        return dp[0][0];
    }

    int solveMem(int idx, int prevIdx, vector<int>& arr, vector<vector<int>> &dp) {
        if(idx >= arr.size())
            return 0;

        if(dp[idx][prevIdx + 1] != -1)
            return dp[idx][prevIdx + 1];

        int incl = 0;
        // only for dp array we use prevIndex + 1
        if(prevIdx == -1 || arr[prevIdx] < arr[idx])
            incl = 1 + solveMem(idx + 1, idx, arr, dp);

        int excl = solveMem(idx + 1, prevIdx, arr, dp);

        return dp[idx][prevIdx + 1] = max(incl, excl);
    }

    int solveRec(int idx, int prevIdx, vector<int>& arr) {
        if(idx >= arr.size())
            return 0;

        // Take current element: must be either first element or greater than the last element we've pushed
        int incl = 0;
        if(prevIdx == -1 || arr[prevIdx] < arr[idx])
            incl = 1 + solveRec(idx + 1, idx, arr);

        // Don't take current element
        int excl = solveRec(idx + 1, prevIdx, arr);

        return max(incl, excl);
    }
};
```

---

## Example

Consider `arr = [1, 3, 2]` (`n = 3`):

```text
idx=2 (arr[2]=2):
  prevIdx=1 (arr[1]=3): 3<2? no → incl=0, excl=dp[3][2]=0 → dp[2][2]=0
  prevIdx=0 (arr[0]=1): 1<2? yes → incl=1+dp[3][3]=1, excl=dp[3][1]=0 → dp[2][1]=1
  prevIdx=-1: always valid → incl=1+dp[3][3]=1, excl=dp[3][0]=0 → dp[2][0]=1

idx=1 (arr[1]=3):
  prevIdx=0 (arr[0]=1): 1<3? yes → incl=1+dp[2][2]=1+0=1, excl=dp[2][1]=1 → dp[1][1]=1
  prevIdx=-1: incl=1+dp[2][2]=1, excl=dp[2][0]=1 → dp[1][0]=1

idx=0 (arr[0]=1):
  prevIdx=-1: incl=1+dp[1][1]=1+1=2, excl=dp[1][0]=1 → dp[0][0]=2
```

`dp[0][0] = 2` → LIS length is **2** (e.g. `[1,3]` or `[1,2]`).

---

## Complexity

- **Time:** `O(n^2)` — `O(n)` values of `idx`, each with `O(n)` values of `prevIdx`, `O(1)` work per cell. (A separate patience-sorting/binary-search technique achieves `O(n log n)`, but isn't used here.)
- **Space:** `O(n^2)` for `solveTab`'s full table; `O(n)` for `solveSpaceOptimised`'s two rolling 1D arrays.

---

## Pattern to Remember

```text
dp[idx][prevIdx+1] = LIS length from idx onward, given last picked element was at prevIdx
  incl (only if prevIdx==-1 or arr[prevIdx]<arr[idx]) → 1 + dp[idx+1][idx+1]   (idx becomes new prevIdx)
  excl                                                 → dp[idx+1][prevIdx+1]

prevIdx shifted by +1 everywhere to represent "no previous element" (-1) as column 0
```

### Key Idea

> **LIS needs two state variables — current position and the index of the last included element — because "can I include this?" depends on comparing against the last pick, not just how far we've scanned.**

# Max Sum Subsequence Such That No Three Consecutive

## Problem

Given an array `arr`, find the **maximum sum** of a subsequence such that **no three consecutive elements** of `arr` are all included (picking 0, 1, or 2 elements in a row is fine; a 3rd in a row is not).

Examples:

```text
arr = [3000, 2000, 1000, 3, 10] → 5013   (3000 + 2000 + 3 + 10 — skip 1000 to avoid 3 in a row)
arr = [1, 2, 3]                 → 5      (2 + 3 — taking all of 1,2,3 would be 3 consecutive)
```

See the worked example below for a fully traced case.

---

## Intuition

At each index `idx`, decide whether to **include** it or **exclude** it, same as most subsequence DPs — but here the decision also depends on **how many elements were just included in a row** ending right before `idx`. That "streak length" (`0`, `1`, or `2`) is the second piece of state: including `arr[idx]` is only legal if the streak is currently `< 2` (otherwise it would become a 3rd consecutive pick), and skipping `arr[idx]` always resets the streak back to `0`, since a skip breaks any run of consecutive picks.

---

## Approach

**Recursive brute force — `solveRec(idx, consecutive, arr, n)`:**

1. Base case: `idx >= n` → `0` (nothing left to add).
2. `excl`: skip `arr[idx]` → `solveRec(idx+1, 0, arr, n)` — the streak resets to `0` since this pick was skipped.
3. `incl`: only valid if `consecutive < 2` → `arr[idx] + solveRec(idx+1, consecutive+1, arr, n)` — the streak grows by one.
4. Return `max(excl, incl)`.

**Memoization — `solveMem(idx, consecutive, arr, n, dp)`:** same recursion, caching `dp[idx][consecutive]`. Both recursive calls must go through `solveMem` (not `solveRec`) so that results are actually cached and reused — calling `solveRec` from inside `solveMem` would still be correct, but silently throws away the memoization and falls back to exponential-time brute force.

**Tabulation — `solveTab(arr)`:**

1. `dp[idx][consecutive]` = best achievable sum from index `idx` onward, given `consecutive` elements immediately before `idx` were already included (`0`, `1`, or `2`).
2. Fill bottom-up, `idx` from `n-1` down to `0`, for every `consecutive` in `0..2`:
   - `excl = dp[idx+1][0]` — skipping resets the streak.
   - `incl = arr[idx] + dp[idx+1][consecutive+1]` only if `consecutive < 2`.
   - `dp[idx][consecutive] = max(incl, excl)`.
3. Return `dp[0][0]` (start of the array, streak `0`).

**Space-optimized tabulation — `solveSpaceOpt(arr)`:**

Since row `idx` only ever reads row `idx+1`, two small arrays of size `3` (`next` = row `idx+1`, `curr` = row being built) replace the full `(n+1) x 3` table, with `next = curr` after each `idx` pass.

---

## Code

```cpp
class Solution {
  public:
    int findMaxSum(vector<int>& arr) {
        return solveSpaceOpt(arr);
    }

    // dp[idx][consecutive] = best sum from idx onward, given `consecutive` already-included elements
    // immediately precede idx (0, 1, or 2). Skipping arr[idx] always resets that run to 0, since
    // arr[idx] breaks the streak regardless of what came before it.
    int solveSpaceOpt(vector<int> &arr) {
        int n = arr.size();
        vector<int> next(3, 0), curr(3, 0);

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int consecutive = 0; consecutive < 3; consecutive++) {
                // exclude arr[idx]: the streak of consecutive picks is broken, so continue from
                // "0 consecutive" regardless of what `consecutive` was here
                int excl = 0 + next[0];

                // include arr[idx] only if doing so wouldn't make this the 3rd consecutive pick
                int incl = 0;
                if(consecutive < 2)
                    incl = arr[idx] + next[consecutive + 1];

                curr[consecutive] = max(incl, excl);
            }
            next = curr;
        }
        return next[0];
    }

    int solveTab(vector<int> &arr) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(3, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int consecutive = 0; consecutive < 3; consecutive++) {
                int excl = 0 + dp[idx + 1][0];

                int incl = 0;
                if(consecutive < 2)
                    incl = arr[idx] + dp[idx + 1][consecutive + 1];

                dp[idx][consecutive] = max(incl, excl);
            }
        }
        return dp[0][0];
    }

    int solveMem(int idx, int consecutive, vector<int> &arr, int n, vector<vector<int>> &dp) {
        if(idx >= n)
            return 0;

        if(dp[idx][consecutive] != -1)
            return dp[idx][consecutive];

        // must recurse through solveMem (not solveRec) here so results actually get cached and
        // reused via dp[][] — calling solveRec would still return correct values, but defeats the
        // whole point of memoization (back to exponential-time brute force)
        int excl = 0 + solveMem(idx + 1, 0, arr, n, dp);

        int incl = 0;
        if(consecutive < 2)
            incl = arr[idx] + solveMem(idx + 1, consecutive + 1, arr, n, dp);

        return dp[idx][consecutive] = max(incl, excl);
    }

    int solveRec(int idx, int consecutive, vector<int> &arr, int n) {
        if(idx >= n)
            return 0;

        //dont include current element, consective count resets to 0
        int excl = 0 + solveRec(idx + 1, 0, arr, n);

        //include current element, then we can also include the next element, but not the one after that
        int incl = 0;
        if(consecutive < 2) {
            incl = arr[idx] + solveRec(idx + 1, consecutive + 1, arr, n);
        }
        return max(excl, incl);
    }
};
```

---

## Example

Consider `arr = [1, 2, 3]` (`n = 3`), using `solveTab`:

```text
Base row dp[3][*] = [0, 0, 0]

idx=2 (arr[2]=3):
  consecutive=0: excl=dp[3][0]=0, incl=3+dp[3][1]=3 → dp[2][0]=max(3,0)=3
  consecutive=1: excl=dp[3][0]=0, incl=3+dp[3][2]=3 → dp[2][1]=3
  consecutive=2: excl=dp[3][0]=0, incl=n/a (consecutive not <2) → dp[2][2]=max(0,0)=0

idx=1 (arr[1]=2):
  consecutive=0: excl=dp[2][0]=3, incl=2+dp[2][1]=2+3=5 → dp[1][0]=max(5,3)=5
  consecutive=1: excl=dp[2][0]=3, incl=2+dp[2][2]=2+0=2 → dp[1][1]=max(2,3)=3
  consecutive=2: excl=dp[2][0]=3, incl=n/a → dp[1][2]=3

idx=0 (arr[0]=1):
  consecutive=0: excl=dp[1][0]=5, incl=1+dp[1][1]=1+3=4 → dp[0][0]=max(4,5)=5
```

`dp[0][0] = 5` → max sum is **5** (e.g. skip `1`, take `2` and `3` — but that's 2 consecutive, allowed — sum `2+3=5`; equivalently taking all three `1+2+3=6` is disallowed since that's 3 consecutive).

---

## Complexity

- **Time:** `O(n)` — `n` values of `idx`, each with a constant `3` values of `consecutive`.
- **Space:** `O(n)` for `solveTab`'s `(n+1) x 3` table; `O(1)` for `solveSpaceOpt`'s two fixed-size-3 rolling arrays.

---

## Pattern to Remember

```text
dp[idx][consecutive] = best sum from idx onward, given `consecutive` picks immediately precede idx
  excl → dp[idx+1][0]                                    (breaking the streak always resets it)
  incl (only if consecutive < 2) → arr[idx] + dp[idx+1][consecutive+1]
```

### Key Idea

> **A "no more than k consecutive picks" constraint just adds a small bounded counter (here `0..2`) to the DP state — since the constraint only ever depends on the length of the current unbroken streak, not on anything further back, the state stays compact instead of needing to track full history.**

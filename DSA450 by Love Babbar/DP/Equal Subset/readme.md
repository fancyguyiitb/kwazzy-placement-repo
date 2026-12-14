# Equal Sum Partition (Subset Sum)

## Problem

Given an array `arr` of positive integers, determine whether it can be **partitioned into two subsets with equal sum**.

Examples:

```text
arr = [1, 5, 11, 5] → true   ({1,5,5} and {11}, both sum to 11)
arr = [1, 2, 3, 5]  → false  (total sum 11 is odd, can't split evenly)
```

---

## Intuition

If the two subsets must have equal sum, the **total sum must be even** — otherwise it's impossible immediately, no DP needed.

If it is even, the problem reduces to: **does some subset sum to exactly `totalSum / 2`?** (Whatever isn't in that subset automatically sums to the other half.) That's the classic **Subset Sum** decision problem — for each element, either include it (reducing the remaining target) or exclude it, same include/exclude branching as [0/1 Knapsack](../0-1%20Knapsack/readme.md), but tracking reachability (`true`/`false`) instead of maximizing value.

---

## Approach

1. Compute `totalSum`. If odd, return `false` immediately.
2. Otherwise, check whether a subset summing to `totalSum / 2` exists.

**Recursive brute force — `solveRec(idx, arr, target)`:**

1. Base cases: `idx` out of bounds or `target < 0` → `false`.
2. `target == 0` → `true` (found a subset that sums exactly to target).
3. `incl`: include `arr[idx]` → `solveRec(idx+1, arr, target - arr[idx])`.
4. `excl`: skip it → `solveRec(idx+1, arr, target)`.
5. Return `incl || excl`.

**Memoization — `solveMem(idx, arr, target, dp)`:** same recursion, caching `dp[idx][target]`.

**Tabulation — `solveTab(arr, target)`:**

1. `dp[i][j]` = whether some subset of `arr[i..n-1]` sums to `j`.
2. Base row: `dp[i][0] = 1` for all `i` — the empty subset always sums to `0`.
3. Fill bottom-up, `i` from `n-1` down to `0`, `j` from `0` to `target`:
   - `incl` — reachable by including `arr[i]`, if `arr[i] <= j`.
   - `excl = dp[i+1][j]` — reachable without `arr[i]`.
   - `dp[i][j] = incl || excl`.
4. Return `dp[0][target]`.

---

## Code

```cpp
class Solution {
  public:
    bool equalPartition(vector<int>& arr) {
        // check: the overall sum MUST be even, or it won't work
        int totalSum = 0;
        for(int el : arr)
            totalSum += el;

        if(totalSum % 2 != 0)
            return false;

        // we now just have to find a subset that has value == totalSum / 2
        return solveTab(arr, totalSum / 2);
    }

    int solveTab(vector<int> &arr, int target) {
        int n = arr.size();
        // dp[i][j] = true if a subset of arr[i..n-1] has a sum of j
        vector<vector<int>> dp(n + 1, vector<int>(target + 1, 0));

        // base case: if target is 0, then true
        for(int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }

        for(int i = n - 1; i >= 0; i--) {
            for(int j = 0; j <= target; j++) {
                // pick current
                int incl = 0;
                if(arr[i] <= j)
                    incl = dp[i + 1][j - arr[i]];

                // don't pick current
                int excl = dp[i + 1][j];

                dp[i][j] = incl || excl;
            }
        }

        return dp[0][target];
    }

    int solveMem(int idx, vector<int> &arr, int target, vector<vector<int>> &dp) {
        if(idx >= arr.size() || target < 0)
            return false;

        if(target == 0)
            return true;

        if(dp[idx][target] != -1)
            return dp[idx][target];

        // pick current
        int incl = solveMem(idx + 1, arr, target - arr[idx], dp);

        // don't pick current
        int excl = solveMem(idx + 1, arr, target, dp);

        return dp[idx][target] = incl || excl;
    }

    bool solveRec(int idx, vector<int> &arr, int target) {
        if(idx >= arr.size() || target < 0)
            return false;

        if(target == 0)
            return true;

        // pick current
        bool incl = solveRec(idx + 1, arr, target - arr[idx]);

        // don't pick current
        bool excl = solveRec(idx + 1, arr, target);

        return incl || excl;
    }
};
```

> **Bug in the original `solveTab`:** it computes `incl = arr[i] + dp[i + 1][j - arr[i]]` instead of just `incl = dp[i + 1][j - arr[i]]`. Since `dp` cells are stored as `int` (`0`/`1`) and then combined with `||`, adding `arr[i]` (a positive value) makes `incl` **always truthy whenever `arr[i] <= j`**, regardless of whether `dp[i+1][j-arr[i]]` was actually `0` or `1`. That means `dp[i][j]` gets incorrectly marked reachable any time the current element alone fits under `j`, even if no valid subset actually sums to `j`. For example, with `arr = [3, 5]` and `target = 4`: no subset sums to `4`, but the buggy code computes `dp[0][4] = (3 + dp[1][1]) || dp[1][4] = (3 + 0) || 0 = 3`, which is truthy — an incorrect `true`. The fix (used in the snippet above) is to drop the `arr[i] +` and just propagate the boolean `dp[i+1][j-arr[i]]`.

---

## Example

Consider `arr = [1, 5, 11, 5]`. `totalSum = 22`, even → target `= 11`.

A subset summing to `11` exists: `{11}` alone, or `{1, 5, 5}`. So `solveTab(arr, 11)` should return `dp[0][11] = true` (with the corrected `incl` line — using the buggy version could still land on `true` here by coincidence, but for the wrong reason, as shown in the bug note above using a different array).

Tracing a small correct slice, `i=2` (`arr[2]=11`), `j=11`:

```text
dp[3][*] = base row (only dp[3][0]=1, rest 0, since i=3 means no elements left)
incl (corrected) = dp[3][11-11] = dp[3][0] = 1  → arr[2]=11 alone reaches target 11
dp[2][11] = 1 || dp[3][11] = true
```

Propagating this `true` up through `i=1` and `i=0` (each layer just needs `excl = dp[i+1][11]` to carry the `true` forward) confirms `dp[0][11] = true` → `equalPartition` returns **true**.

---

## Complexity

- **Time:** `O(n * sum)` — one DP cell per `(idx, target)` pair, computed in `O(1)`.
- **Space:** `O(n * sum)` for the 2D table; reducible to `O(sum)` since each row only depends on the row below it (same argument as in [0/1 Knapsack](../0-1%20Knapsack/readme.md)).

---

## Pattern to Remember

```text
totalSum odd → immediately false
else: subset-sum(arr, totalSum / 2)

dp[i][j] = can arr[i..n-1] reach sum j?
  incl = dp[i+1][j - arr[i]]   (if arr[i] <= j)
  excl = dp[i+1][j]
  dp[i][j] = incl || excl

base: dp[i][0] = true for all i   (empty subset sums to 0)
```

### Key Idea

> **Equal partition reduces to subset-sum for totalSum/2 — same include/exclude 2D DP as 0/1 Knapsack, but tracking boolean reachability instead of maximum value.**

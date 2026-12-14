# 0/1 Knapsack

## Problem

Given `n` items, each with a `weight` and a `value`, and a knapsack of capacity `W`, choose a subset of items (each item taken **at most once** — hence "0/1") that **maximizes total value** without exceeding total weight `W`.

Examples:

```text
val = [60, 100, 120], wt = [10, 20, 30], W = 50
→ 220   (take items with wt=20 and wt=30 → value 100+120=220)
```

---

## Intuition

Unlike unbounded coin change, each item can be used **at most once** — so once you decide to include or exclude item `idx`, you must move on to `idx+1` regardless (no "take the same item again" branch).

At each item, there's a binary choice: **include it** (if it fits within remaining capacity) or **exclude it**. Two changing parameters — `idx` (which items remain) and `maxWt`/`j` (remaining capacity) — make this a classic 2D DP.

---

## Approach

**Recursive brute force — `solveRec(idx, maxWt, val, wt)`:**

1. Base case: `idx >= val.size()` → no items left, value contributed = `0`.
2. `incl`: if `wt[idx] <= maxWt`, take it — `val[idx] + solveRec(idx+1, maxWt - wt[idx], ...)`.
3. `excl`: skip it — `solveRec(idx+1, maxWt, ...)`.
4. Return `max(incl, excl)`.

**Memoization — `solveMem(idx, maxWt, val, wt, dp)`:**

Same recursion, caching `dp[idx][maxWt]` to avoid recomputation across overlapping `(idx, maxWt)` states.

**Tabulation — `solveTab(W, val, wt)`:**

1. `dp[i][j]` = best value achievable using items `i..n-1` with capacity `j`.
2. Base row `dp[n][*] = 0` (no items left) — handled implicitly by the array's zero-initialization.
3. Fill bottom-up, `i` from `n-1` down to `0`, `j` from `0` to `W`:
   - `incl = val[i] + dp[i+1][j - wt[i]]` if `wt[i] <= j`, else `0`.
   - `excl = dp[i+1][j]`.
   - `dp[i][j] = max(incl, excl)`.
4. Answer is `dp[0][W]`.

---

## Code

```cpp
class Solution {
  public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        return solveTab(W, val, wt);
    }

    int solveTab(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

        for(int i = n - 1; i >= 0; i--) {
            for(int j = 0; j <= W; j++) {
                // take current item if it fits
                int incl = 0;
                if(wt[i] <= j)
                    incl = val[i] + dp[i + 1][j - wt[i]];

                // don't take current item
                int excl = dp[i + 1][j];

                // return max
                dp[i][j] = max(incl, excl);
            }
        }

        return dp[0][W];
    }

    int solveMem(int idx, int maxWt, vector<int> &val, vector<int> &wt, vector<vector<int>> &dp) {
        // base case: no more items to carry
        if(idx >= val.size())
            return 0;

        if(dp[idx][maxWt] != -1)
            return dp[idx][maxWt];

        // take current item if it fits
        int incl = 0;
        if(wt[idx] <= maxWt)
            incl = val[idx] + solveMem(idx + 1, maxWt - wt[idx], val, wt, dp);

        // don't take current item
        int excl = solveMem(idx + 1, maxWt, val, wt, dp);

        // return max
        return dp[idx][maxWt] = max(incl, excl);
    }

    int solveRec(int idx, int maxWt, vector<int> &val, vector<int> &wt) {
        // base case: no more items to carry
        if(idx >= val.size())
            return 0;

        // take current item if it fits
        int incl = 0;
        if(wt[idx] <= maxWt)
            incl = val[idx] + solveRec(idx + 1, maxWt - wt[idx], val, wt);

        // don't take current item
        int excl = solveRec(idx + 1, maxWt, val, wt);

        // return max
        return max(incl, excl);
    }
};
```

> **Space-optimization note:** the source comments claim optimization "is not possible... because we may need to access any previous row." That's actually not the case here: `dp[i][j]` depends **only** on `dp[i+1][...]` — the row for the *next* item index, which (since `i` runs from `n-1` down to `0`) is exactly the row computed in the previous outer iteration. A single 1D array of size `W+1`, overwritten in place each iteration of `i` (reading old values before they're overwritten for the current `i`, or iterating `j` in either direction since nothing in this recurrence references the same row), reduces this to `O(W)` space — this is the standard 0/1 knapsack space optimization.

---

## Example

Consider a smaller instance: `val = [60, 100, 120], wt = [10, 20, 30], W = 30` (`n = 3`):

```text
dp[3][j] = 0 for all j   (no items left)

i=2 (wt=30, val=120):
  j=0..29: doesn't fit → incl=0, excl=dp[3][j]=0 → dp[2][j]=0
  j=30:    fits → incl=120+dp[3][0]=120, excl=dp[3][30]=0 → dp[2][30]=120

i=1 (wt=20, val=100):
  j=0..19: doesn't fit → dp[1][j]=dp[2][j]=0
  j=20..29: fits → incl=100+dp[2][j-20]=100+0=100, excl=dp[2][j]=0 → dp[1][j]=100
  j=30:    fits → incl=100+dp[2][10]=100+0=100, excl=dp[2][30]=120 → dp[1][30]=120

i=0 (wt=10, val=60):
  j=0..9:  doesn't fit → dp[0][j]=dp[1][j]
  j=10..19: fits → incl=60+dp[1][j-10], excl=dp[1][j]
     j=10: incl=60+dp[1][0]=60, excl=dp[1][10]=0 → dp[0][10]=60
  j=20..29: fits → incl=60+dp[1][j-10]
     j=20: incl=60+dp[1][10]=60, excl=dp[1][20]=100 → dp[0][20]=100
  j=30:    fits → incl=60+dp[1][20]=60+100=160, excl=dp[1][30]=120 → dp[0][30]=160
```

`dp[0][30] = 160` → achieved by taking items with `wt=10` and `wt=20` (values `60+100=160`), which beats taking just `wt=30` alone (`120`).

---

## Complexity

- **Time:** `O(n * W)` — one DP cell per `(idx, capacity)` pair, computed in `O(1)`.
- **Space:** `O(n * W)` for the 2D table as written; reducible to `O(W)` since each row depends only on the row below it (see note above).

---

## Pattern to Remember

```text
dp[i][j] = best value using items[i..n-1] with capacity j
  incl = val[i] + dp[i+1][j - wt[i]]   (if wt[i] <= j)
  excl = dp[i+1][j]
  dp[i][j] = max(incl, excl)

base: dp[n][*] = 0   (no items left)
```

### Key Idea

> **Each item is used at most once, so the recursion always advances to idx+1 regardless of the include/exclude choice — the classic include-vs-exclude 2D DP, space-reducible to O(W) since each row only reads the row directly below it.**

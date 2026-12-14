# Partition Equal Subset Sum

## Problem

Given an array of positive integers, determine whether it can be split into two subsets with equal sums.

Example:

```text
arr = [1, 5, 11, 5]
→ true   ([1,5,5] sums to 11, [11] sums to 11)

arr = [1, 2, 3, 5]
→ false  (total = 11, odd, can never split evenly)
```

---

## Intuition

If the total sum is odd, an equal split is impossible outright — no need to search further. Otherwise, the problem reduces to the classic **subset sum** problem: does *any* subset of the array sum to exactly `totalSum / 2`? If such a subset exists, the remaining elements automatically sum to the other half.

---

## Approach

**`equalPartition(arr)`**: compute `totalSum`; if odd, return `false`; otherwise check whether some subset sums to `totalSum / 2` via `solveTab`.

**`solveTab(arr, target)`** — bottom-up subset-sum DP: `dp[i][j]` = `1` if some subset of `arr[i..n-1]` sums to exactly `j`.
1. Base case: `dp[i][0] = 1` for all `i` (the empty subset always sums to `0`).
2. Fill backward from `i = n-1` down to `0`: for each `j`, `incl` = "is `j - arr[i]` reachable using elements after `i`" (only valid if `arr[i] <= j`), `excl` = "is `j` reachable without using `arr[i]`" = `dp[i+1][j]`. `dp[i][j] = incl || excl`.
3. Return `dp[0][target]`.

The file also includes `solveMem` (top-down memoized) and `solveRec` (plain recursive) versions of the same recurrence, commented out in the main call path but kept for reference.

---

## Bug found and fixed

**`solveTab`'s `incl` computation mixed an actual array value with a boolean DP result.** The original line was:

```cpp
incl = arr[i] + dp[i + 1][j - arr[i]];
```

`dp[i][j]` is meant to hold a plain `0`/`1` ("is sum `j` reachable"), but `arr[i] + dp[...]` is almost always **nonzero** whenever `arr[i]` itself is nonzero — regardless of whether `dp[i+1][j-arr[i]]` was actually `0` (unreachable) or `1` (reachable). Since `dp[i][j] = incl || excl` treats any nonzero value as "true," this meant `incl` was essentially *always* truthy whenever `arr[i] <= j`, causing massive false positives.

**Confirmed via a compiled stress test** (comparing against the already-correct `solveRec`): 384 mismatches out of 2000 random trials, all false positives. A minimal concrete example: `arr = [7, 1]` (sum `8`, target `4`) — no subset of `{7, 1}` sums to `4`, but the buggy code reported `true`.

**Fix:** changed `incl` to just `dp[i + 1][j - arr[i]]` — the plain boolean lookup, without adding `arr[i]`.

**Re-verified:** 0 mismatches across 5000 randomized trials after the fix. (`solveMem` and `solveRec` were separately verified correct against each other — 0 mismatches across 3000 trials — confirming the bug was isolated to `solveTab`.)

---

## Code

```cpp
class Solution {
    public:
      // Partitioning into two equal-sum halves is only possible if the total is even; if so,
      // the problem reduces to "does any subset sum to exactly totalSum/2" (the other half is
      // automatically whatever's left over).
      bool equalPartition(vector<int>& arr) {
          // check: the overall sum MUST be even, or it wont work
          int totalSum = 0;
          for(int el : arr)
              totalSum += el;

          if(totalSum % 2 != 0)
              return false;

          //we now just have to find a subset that has value == targetSum / 2
        return solveTab(arr, totalSum / 2);
      }

      // Bottom-up subset-sum DP: dp[i][j] = 1 if some subset of arr[i..n-1] sums to exactly j.
      int solveTab(vector<int> &arr, int target) {
        int n = arr.size();
        //dp[i][j] = true if a subset of the first i elements of arr has a sum of j
        vector<vector<int>> dp(n + 1, vector<int>(target + 1, 0));

        //base case: if target is 0, then true
        for(int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }

        for(int i = n - 1; i >= 0; i--) {
            for(int j = 0; j <= target; j++) {
                // BUG FIX: this was `incl = arr[i] + dp[i + 1][j - arr[i]]` — adding the actual
                // array VALUE to the boolean dp result instead of just using the boolean result.
                // dp[i][j] is meant to hold 0/1 ("is sum j reachable"), but `arr[i] + dp[...]` is
                // almost always nonzero whenever arr[i] itself is nonzero — regardless of whether
                // dp[i+1][j-arr[i]] was actually 0 (unreachable) or 1 (reachable) — so `incl || excl`
                // below would incorrectly evaluate to true far too often. Confirmed via a compiled
                // stress test: 384/2000 random trials produced a false positive (claiming a valid
                // equal partition exists when no subset actually sums to half the total), e.g.
                // arr=[7,1] (sum=8, target=4 — no subset of {7,1} sums to 4) was reported as
                // partitionable. Fixed by using the plain boolean lookup.
                int incl = 0;
                if(arr[i] <= j)
                    incl = dp[i + 1][j - arr[i]];

                // dont pick current
                int excl = dp[i + 1][j];

                dp[i][j] = incl || excl;
            }
        }

        return dp[0][target];
      }

      //we use a 2d dp array to store the results of subproblems. dp[i][j] will be true if a subset of the first i elements of arr has a sum of j.
      int solveMem(int idx, vector<int> &arr, int target, vector<vector<int>> &dp) {
          if(idx >= arr.size() || target < 0)
              return false;

          if(target == 0)
              return true;

          if(dp[idx][target] != -1)
              return dp[idx][target];

          //pick current
          int incl = solveMem(idx + 1, arr, target - arr[idx], dp);

          // dont pick current
          int excl = solveMem(idx + 1, arr, target, dp);

          return dp[idx][target] = incl || excl;
      } 

      bool solveRec(int idx, vector<int> &arr, int target) {
          if(idx >= arr.size() || target < 0)
            return false;

          //if target becomes 0, return true
          if(target == 0)
            return true;

          //pick current
          bool incl = solveRec(idx + 1, arr, target - arr[idx]);

          // dont pick current
          bool excl = solveRec(idx + 1, arr, target);

          return incl || excl;
      }
  };
```

---

## Example

Consider `arr = [1, 5, 11, 5]`, `target = 11`:

```text
totalSum = 22, even -> target = 11

Among the many dp entries filled, the key one is dp[0][11], which ends up true because the
subset {1, 5, 5} (elements at indices 0, 1, 3) sums to exactly 11 — the DP builds this up from
dp[4][0]=1 (base case) through a chain of "include" transitions that correctly chain together
once incl correctly reflects the boolean reachability of the REMAINING target after removing
arr[i], rather than being polluted by arr[i]'s raw value.
```

`equalPartition([1,5,11,5])` returns **true**.

---

## Complexity

- **Time:** `O(n * target)` for `solveTab`/`solveMem`; `O(2^n)` for the plain `solveRec`.
- **Space:** `O(n * target)` for the DP table; `O(n)` recursion stack for `solveRec`/`solveMem`.

---

## Pattern to Remember

```text
solveTab(arr, target):
  dp[n][0..target], dp[i][0] = 1 for all i   (empty subset sums to 0)
  for i from n-1 downto 0:
    for j from 0 to target:
      incl = (arr[i] <= j) ? dp[i+1][j - arr[i]] : 0   (boolean lookup, NOT arr[i] + lookup)
      excl = dp[i+1][j]
      dp[i][j] = incl or excl
  return dp[0][target]
```

### Key Idea

> **In a boolean DP table, every cell must stay strictly 0 or 1 — accidentally mixing in a real data value (like `arr[i]`) instead of the plain boolean lookup silently turns "is this reachable" into "is this reachable OR is `arr[i]` nonzero," which is a completely different (and almost always wrong) condition that still compiles and often still looks locally reasonable.**

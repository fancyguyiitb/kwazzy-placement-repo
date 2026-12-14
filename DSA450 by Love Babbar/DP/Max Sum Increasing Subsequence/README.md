# Maximum Sum Increasing Subsequence

## Problem
Given an array `arr`, find the sum of the maximum sum increasing subsequence (a subsequence where elements are strictly increasing, and the sum of its elements is maximized).

## Approach
This is a variation of the Longest Increasing Subsequence (LIS) problem, where instead of tracking length we track sum.

State: `solve(idx, prevIndex)` = max sum achievable considering elements from `idx` to `n-1`, given that the last picked element is at `prevIndex`.

At each index we choose:
- **Include** `arr[idx]`: only allowed if `prevIndex == -1` or `arr[prevIndex] < arr[idx]`. Value = `arr[idx] + solve(idx + 1, idx)`.
- **Exclude** `arr[idx]`: Value = `solve(idx + 1, prevIndex)`.

Answer = `max(incl, excl)`, and the overall answer is the max value seen across all states (since the subsequence doesn't need to end at the last index).

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion, O(2^n) time.
2. **`solveMem`** — Top-down memoization using `dp[idx][prevIndex + 1]` (the `+1` shifts index to handle `prevIndex == -1`). O(n^2) time, O(n^2) space.
3. **`solveTab`** — Bottom-up tabulation, same complexity, iterative instead of recursive.
4. **`solveSpaceOptimised`** — Since `dp[idx]` only depends on `dp[idx + 1]`, we keep just two rows (`curr` and `next`) instead of the full 2D table. O(n^2) time, O(n) space.

`maxSumIS` (the entry point used by the judge) calls `solveSpaceOptimised`.

## Complexity
- Time: O(n^2)
- Space: O(n) (space-optimized version), O(n^2) (memoization/tabulation versions)

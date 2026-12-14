# Minimum Jumps to Reach End of Array

## Problem
Given an array `arr` where `arr[i]` is the maximum number of steps you can jump forward from index `i`, find the minimum number of jumps needed to reach the last index. Return `-1` if it's not possible.

## Approach
State: `solve(idx)` = minimum jumps needed to reach the last index, starting from `idx`.

Base case: if `idx` is at (or past) the last index, `0` jumps are needed.

Transition: from `idx`, try every jump length from `1` to `arr[idx]`, recurse into `idx + jump`, and take:
```
dp[idx] = 1 + min(dp[idx + jump]) over all valid jumps
```
`INT_MAX` is used as a sentinel for "unreachable," with overflow checks before adding `1` to it.

Edge case: if `arr[0] == 0`, we can't move at all, so the answer is immediately `-1`.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion, tries every jump length from every index, updating a shared `ans` when the last index is reached. Exponential time (no memoization).
2. **`solveMem`** — Top-down memoization with `dp[idx]`. O(n * maxJump) time, O(n) space.
3. **`solveTab`** — Bottom-up tabulation, iterating from `n-2` down to `0`. Same complexity, iterative.

**No space-optimized version**: unlike typical linear DP, the transition at `idx` depends on `dp[idx + jump]` for potentially every index between `idx+1` and `n-1` (not just the immediately next state), so the full `dp` array must be retained — this is called out directly in the code comments.

`minJumps` (the entry point used by the judge) calls `solveTab`, then converts `INT_MAX` (unreachable) into `-1`.

## Complexity
- Time: O(n^2) worst case (each index can jump up to `n-1` steps)
- Space: O(n)

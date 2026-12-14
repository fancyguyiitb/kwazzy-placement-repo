# Minimum Jumps to Reach End of Array

## Problem

Given an array `arr` where `arr[i]` is the maximum number of steps that can be jumped forward from index `i`, find the **minimum number of jumps** needed to reach the last index. Return `-1` if it's not possible.

Examples:

```text
arr = [2, 3, 1, 1, 4] → 2   (0 -> 1 -> 4)
arr = [0]              → 0   (already at the last index, no jump needed)
arr = [0, 1]            → -1  (stuck at index 0, can't move at all)
```

---

## Intuition

From each index `idx`, every jump length from `1` up to `arr[idx]` is a valid move to a new index. This branches out into a tree of possible paths — the goal is the shortest path (fewest jumps) to the last index, which is naturally expressed as "try every possible jump length from here, and take whichever leads to the end in the fewest additional jumps."

---

## Approach

**`solveRec(idx, arr, n)`:** returns the minimum number of jumps needed to reach the last index, starting from `idx`.

1. Base case: `idx >= n-1` (already at or past the last index) → `0` jumps needed.
2. Base case: `arr[idx] == 0` (stuck — can't move from here) → `INT_MAX` (unreachable via this path).
3. Otherwise, try every jump length `1..arr[idx]`: for each valid `nextIdx = idx + jump` (within bounds), recurse to find the jumps needed from there. If that's reachable (`!= INT_MAX`), it contributes `jumps + 1` (the `+1` for the jump just taken) as a candidate; take the `min` over all jump lengths tried.

**`solveMem(idx, arr, n, dp)`:** same recursion, caching `dp[idx]`.

**`minJumpsToReachEnd(arr)`:**

1. **Edge case — single-element array**: if `n == 1`, index `0` *is* the last index, so `0` jumps are needed. This must be checked **before** the `arr[0] == 0` check below — otherwise an array like `[0]` would incorrectly report `-1` (treating it as "stuck," when actually there's nowhere left to go).
2. **Edge case — stuck at the start**: if `arr[0] == 0` (and `n > 1`), index `0` can't move anywhere, so the end is unreachable → `-1`.
3. Otherwise, call `solveRec(0, arr, n)` and convert a remaining `INT_MAX` (unreachable) into `-1`.

---

## Code

```cpp
class Solution {
    public:
        int minJumpsToReachEnd(vector<int> &arr) {
            int n = arr.size();
            // a single-element array is already "at the end" (index 0 is the last index), so 0
            // jumps are needed — this must be checked BEFORE the arr[0]==0 check below, otherwise
            // e.g. arr = [0] would incorrectly report -1 (unreachable) instead of 0
            if(n == 1) return 0;
            //base case
            if(arr[0] == 0) return -1; //if first element is 0, we can't move anywhere
            int ans = solveRec(0, arr, n);
            return ans == INT_MAX ? -1 : ans; //if ans is INT_MAX, it means we can't reach the end
        }

        int solveMem(int idx, vector<int> &arr, int n, vector<int> &dp) {
            if(idx >= n - 1) return 0; //if we have reached the end, return 0
            if(arr[idx] == 0) return INT_MAX; //if we can't move from this index, return INT_MAX
            if(dp[idx] != -1) return dp[idx]; //if we have already calculated the answer for this index, return it

            int minJumps = INT_MAX;

            for(int jump = 1; jump <= arr[idx]; jump++) {
                int nextIdx = idx + jump;
                if(nextIdx < n) {
                    int jumps = solveMem(nextIdx, arr, n, dp);

                    if(jumps != INT_MAX) {
                        minJumps = min(minJumps, jumps + 1); //add 1 for the current jump
                    }
                }
            }

            return dp[idx] = minJumps; //store the answer in dp array and return it
        }

        int solveRec(int idx, vector<int> &arr, int n) {
            if(idx >= n - 1) return 0; //if we have reached the end, return 0
            if(arr[idx] == 0) return INT_MAX; //if we can't move from this index, return INT_MAX

            int minJumps = INT_MAX;

            for(int jump = 1; jump <= arr[idx]; jump++) {
                int nextIdx = idx + jump;
                if(nextIdx < n) {
                    int jumps = solveRec(nextIdx, arr, n);

                    if(jumps != INT_MAX) {
                        minJumps = min(minJumps, jumps + 1); //add 1 for the current jump
                    }
                }
            }

            return minJumps;
        }
};
```

---

## Example

Consider `arr = [2, 3, 1, 1, 4]` (`n = 5`, expected answer `2`, via `0 -> 1 -> 4`):

```text
solveRec(3,...): arr[3]=1, jump=1 -> nextIdx=4 (base, idx>=n-1) -> jumps=0 -> minJumps=1
solveRec(3) = 1

solveRec(2,...): arr[2]=1, jump=1 -> nextIdx=3 -> jumps=solveRec(3)=1 -> minJumps=2
solveRec(2) = 2

solveRec(1,...): arr[1]=3
  jump=1 -> nextIdx=2 -> jumps=solveRec(2)=2 -> minJumps=3
  jump=2 -> nextIdx=3 -> jumps=solveRec(3)=1 -> minJumps=2
  jump=3 -> nextIdx=4 (base) -> jumps=0 -> minJumps=1
solveRec(1) = 1

solveRec(0,...): arr[0]=2
  jump=1 -> nextIdx=1 -> jumps=solveRec(1)=1 -> minJumps=2
  jump=2 -> nextIdx=2 -> jumps=solveRec(2)=2 -> minJumps=min(2,3)=2
solveRec(0) = 2
```

`minJumpsToReachEnd` returns **2** — the path `0 → 1 → 4`.

---

## Complexity

- **Time:** `solveRec` is exponential in the worst case (`O(2^n)`-ish, heavy overlap between subproblems) since it's unmemoized; `solveMem` brings it down to `O(n * max(arr[i]))` — each of the `n` indices is computed once, with up to `arr[idx]` jump lengths tried per index.
- **Space:** `O(n)` for `dp` and recursion depth.

---

## Pattern to Remember

```text
solveRec(idx):
  idx >= n-1        -> 0                (already at/past the end)
  arr[idx] == 0     -> INT_MAX          (stuck, unreachable)
  otherwise: for jump in [1, arr[idx]]:
    nextIdx = idx + jump (if in bounds)
    candidate = solveRec(nextIdx) + 1   (only if reachable)
  return min(candidates)
```

### Key Idea

> **A "reachability with a cost" problem like this is a shortest-path search in disguise — every index is a node, every valid jump length is an edge, and "minimum jumps" is just shortest-path-in-an-unweighted-graph, expressed recursively as "1 + the best result from wherever I could jump to."**

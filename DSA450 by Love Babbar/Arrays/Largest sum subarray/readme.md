# Largest Sum Subarray (Kadane's Algorithm)

## Problem

Given an array `arr`, find the **maximum sum** of any contiguous subarray.

Examples:

```text
arr = [-2, 1, -3, 4, -1, 2, 1, -5, 4] → 6   ([4, -1, 2, 1])
arr = [-3, -1, -2]                    → -1  (single element -1, the least negative)
```

---

## Intuition

**Kadane's algorithm** is the standard `O(n)` solution: keep a running sum as you scan left to right. If that running sum ever goes negative, it can only drag down anything appended after it — so it's never beneficial to keep it around. Resetting it to `0` is equivalent to "abandoning the current subarray and starting fresh from the next element," without needing to explicitly track subarray start/end indices.

The recursive version (`solveRec`) expresses the same idea differently: define `solveRec(index)` as "the max sum of a subarray that starts **exactly** at `index`." Then either extend into `index+1`'s best starting subarray (if that's a net positive contribution) or just take `arr[index]` alone. The overall answer isn't `solveRec(0)` — it's the best value seen across **all** starting indices, tracked via the shared `ans` reference.

---

## Approach

**`solveKadane(arr)`:**

1. `sum = 0`, `ans = INT_MIN`.
2. For each element: if `sum < 0`, reset it to `0` (drop the negative prefix). Add the current element to `sum`. Update `ans = max(ans, sum)`.
3. Return `ans`.

**`solveRec(index, arr, n, ans)`:**

1. Base case: `index == n-1` (last element) — update `ans` with `arr[index]` and return it (a single-element subarray is the only option here).
2. `extendCurrentSubarray = arr[index] + solveRec(index+1, ...)` — prepend `arr[index]` onto whatever the best subarray starting at `index+1` turns out to be.
3. `startNewSubarray = arr[index]` — just take this element alone.
4. `currAns = max(extendCurrentSubarray, startNewSubarray)`. Algebraically this equals `arr[index] + max(solveRec(index+1), 0)` — i.e. only extend into the suffix if doing so is a net positive; otherwise start fresh.
5. Update the shared `ans = max(ans, currAns)` (this is what makes the answer "best over all starting points," not just the value returned from the top call) and return `currAns`.

---

## Code

```cpp
class Solution {
public:
    int maxSubarraySum(vector<int> &arr) {
        return solveKadane(arr);
    }

    // Kadane's algorithm: a negative running sum can only drag down anything appended after it,
    // so it's never beneficial to carry it forward — resetting to 0 is equivalent to "starting a
    // new subarray here" without needing to track subarray boundaries explicitly.
    int solveKadane(vector<int> &arr) {
        int ans = INT_MIN;
        int sum = 0;

        for(int i = 0; i < arr.size(); i++) {
            if(sum < 0) {
                sum = 0; //reset the sum if it becomes negative
            }
            sum += arr[i];
            ans = max(ans, sum);
        }

        return ans;
    }

    // solveRec(index) = max sum of a subarray that STARTS EXACTLY at `index` (not "anywhere from
    // index onward"). The global best (any starting point) is tracked separately via `ans`, updated
    // at every recursion level, so the final answer doesn't depend on which index the top call used.
    int solveRec(int index, vector<int> &arr, int n, int &ans) {
        if(index == n-1) {
            //update the ans with the last element of the array
            ans = max(ans, arr[index]);
            return arr[index];
        }

        //extend current subarray to include the next element
        int extendCurrentSubarray = arr[index] + solveRec(index+1, arr, n, ans);
        //start a new subarray from the next element
        int startNewSubarray = arr[index];

        // currAns = max(arr[index] + solveRec(index+1), arr[index])
        //         = arr[index] + max(solveRec(index+1), 0)
        // i.e. only extend into the suffix's best-starting-here subarray if it's actually positive —
        // otherwise a fresh subarray of just arr[index] alone is at least as good
        int currAns = max(extendCurrentSubarray, startNewSubarray);
        ans = max(ans, currAns);

        return currAns;
    }
};
```

---

## Example

Consider `arr = [-2, 1, -3, 4, -1, 2, 1, -5, 4]`, using `solveKadane`:

```text
i=0: sum(0) not<0; sum+=-2=-2; ans=max(-INF,-2)=-2
i=1: sum(-2)<0 -> reset 0; sum+=1=1; ans=max(-2,1)=1
i=2: sum(1) not<0; sum+=-3=-2; ans=max(1,-2)=1
i=3: sum(-2)<0 -> reset 0; sum+=4=4; ans=max(1,4)=4
i=4: sum(4) not<0; sum+=-1=3; ans=max(4,3)=4
i=5: sum(3) not<0; sum+=2=5; ans=max(4,5)=5
i=6: sum(5) not<0; sum+=1=6; ans=max(5,6)=6
i=7: sum(6) not<0; sum+=-5=1; ans=max(6,1)=6
i=8: sum(1) not<0; sum+=4=5; ans=max(6,5)=6
```

`solveKadane` returns **6** — from subarray `[4, -1, 2, 1]`.

---

## Complexity

- **Time:** `O(n)` for both `solveKadane` (single pass) and `solveRec` (each index visited once).
- **Space:** `O(1)` for `solveKadane`; `O(n)` recursion depth for `solveRec`.

---

## Pattern to Remember

```text
sum = 0, ans = -INF
for x in arr:
  if sum < 0: sum = 0    // drop a losing prefix
  sum += x
  ans = max(ans, sum)
return ans
```

### Key Idea

> **A negative running sum is pure liability — it can never help a future subarray, so the moment it goes negative, the optimal move is to abandon it and restart from the next element. That single observation is what collapses an apparently `O(n^2)` "try every subarray" problem into a linear scan.**

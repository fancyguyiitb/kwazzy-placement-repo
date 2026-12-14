# Array Removals to Limit Max-Min Diff

## Problem

Given an array `arr` and an integer `k`, find the **minimum number of elements to remove** so that the difference between the **maximum and minimum** of the remaining elements is **at most `k`**.

Examples:

```text
arr = [1, 5, 6, 2, 8], k = 2 → 3   (keep {1,2} or {5,6}, remove the other 3)
arr = [1, 2, 3, 4, 5],  k = 100 → 0 (already within range)
```

---

## Intuition

**Sort the array first.** Once sorted, the key insight is: if some *set* of retained elements has `max - min <= k`, then keeping the **entire contiguous sorted range** between that min and max is always at least as good — every value in between also satisfies the width constraint, so including them costs nothing and can only help. This means the optimal retained set, after sorting, is always some **contiguous window** of the sorted array. So the problem reduces to: find the **longest contiguous window** where `arr[right] - arr[left] <= k`, and remove everything outside it — a classic **sliding window** problem.

---

## Approach

1. **Sort `arr`** — this is what makes "optimal kept set = a contiguous window" true.
2. **Two-pointer sliding window**: `left` starts at `0`; for each `right` from `0` to `n-1`:
   - While the current window's width `arr[right] - arr[left]` exceeds `k`, shrink from the left (`left++`) — since `arr` is sorted, `arr[right]` is the window's max and `arr[left]` is its min, so this check directly reflects the max-min constraint.
   - Once the window is valid, record its size: `maxWindowSize = max(maxWindowSize, right - left + 1)`.
3. `left` never resets between iterations of `right` — it only ever moves forward, which keeps the whole scan `O(n)` (each element is added to the window once via `right` and removed at most once via `left`).
4. Return `n - maxWindowSize` — keep the largest valid window, remove everything else.

---

## Code

```cpp
class Solution {
  public:
    int removals(vector<int>& arr, int k) {
        //sort the array and find the minimum number of elements to remove such that the difference between the maximum and minimum element is less than or equal to k
        // Sorting is what makes a sliding window valid here: once sorted, any set of retained
        // elements whose max-min <= k can always be replaced by the contiguous sorted range between
        // its min and max without losing any elements (everything in between also satisfies the
        // width constraint) — so the optimal kept set is always a contiguous window post-sort.
        sort(arr.begin(), arr.end());
        int n = arr.size();

        //find longest subarray such that the difference between the maximum and minimum element is less than or equal to k
        int left = 0;
        int maxWindowSize = 0;
        for(int right = 0; right < n; right++) {
            // shrink from the left until the window [left, right] satisfies max-min <= k again;
            // since arr is sorted, arr[right] is the window's max and arr[left] is its min
            while (arr[right] - arr[left] > k) {
                left++;
            }

            maxWindowSize = max(maxWindowSize, right - left + 1);
        }

        // keep the largest valid window, remove everything else
        return n - maxWindowSize;
    }
};
```

---

## Example

Consider `arr = [1, 5, 6, 2, 8]`, `k = 2`:

```text
sorted arr = [1, 2, 5, 6, 8]

right=0 (arr[0]=1): window [0,0]=[1], width=1-1=0<=2 → size=1, maxWindowSize=1
right=1 (arr[1]=2): window [0,1]=[1,2], width=2-1=1<=2 → size=2, maxWindowSize=2
right=2 (arr[2]=5): width=5-1=4>2 → shrink: left=1, width=5-2=3>2 → shrink: left=2, width=5-5=0<=2
                     window [2,2]=[5], size=1, maxWindowSize stays 2
right=3 (arr[3]=6): width=6-5=1<=2 → window [2,3]=[5,6], size=2, maxWindowSize stays 2
right=4 (arr[4]=8): width=8-5=3>2 → shrink: left=3, width=8-6=2<=2
                     window [3,4]=[6,8], size=2, maxWindowSize stays 2
```

`maxWindowSize = 2`, so `removals` returns `5 - 2 = 3` — keep any width-`2` window like `{1,2}`, `{5,6}`, or `{6,8}`, and remove the other 3 elements.

---

## Complexity

- **Time:** `O(n log n)` — dominated by the initial sort; the two-pointer scan itself is `O(n)` since `left` only moves forward.
- **Space:** `O(1)` extra (sorting in place; excludes the sort's own internal space).

---

## Pattern to Remember

```text
sort(arr)
two pointers left=0, right sweeping 0..n-1:
  while arr[right] - arr[left] > k: left++
  track max window size (right - left + 1)
answer = n - maxWindowSize
```

### Key Idea

> **When the constraint to satisfy is "max - min <= k" over a subset, sorting turns "find the best subset" into "find the best contiguous window" — because sorting guarantees any valid unsorted subset can be replaced by an equally-valid (and equally-or-more numerous) contiguous range without violating the constraint.**

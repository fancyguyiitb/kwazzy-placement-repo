# Painter's Partition Problem

## Problem

Given an array `arr` where `arr[i]` is the time needed to paint board `i` (1 unit time per unit length, boards must be painted in contiguous order), and `k` painters working in parallel (each painter takes a contiguous range of boards, and all painters work simultaneously), find the **minimum possible time** to paint all boards, minimizing the maximum time any single painter spends.

Examples:

```text
arr = [10, 20, 30, 40], k = 2 → 60   (painter 1: [10,20,30]=60, painter 2: [40]=40)
```

This is structurally the same problem as the [Book Allocation Problem](../Book%20allocation%20problem/readme.md) — "painters" and "boards" here play the exact role "students" and "books" play there.

---

## Intuition

**Binary search on the answer**: search over candidate values of the "max time per painter" cap. As that cap increases, the number of painters needed to keep every painter under it only ever decreases (or stays the same) — that monotonicity is what makes the search valid. `countPainters(arr, maxTime)` greedily computes the minimum number of painters needed for a given cap: walk the boards left to right, keep adding to the current painter's running total while it still fits under `maxTime`, and start a new painter the moment it wouldn't.

---

## Approach

1. Binary search range: `low = max(arr)` (no painter can take less time than the single longest board) to `high = sum(arr)` (one painter doing every board).
2. While `low <= high`:
   - `mid` = candidate time cap.
   - `reqdPainters = countPainters(arr, mid)`.
   - If `reqdPainters > k`: too many painters would be needed under this cap — it's infeasible, so allow more time per painter: `low = mid + 1`.
   - Otherwise (`reqdPainters <= k`): this cap is feasible — try to do even better: `high = mid - 1`.
3. Return `low`, which converges to the smallest feasible time cap.

---

## Code

```cpp
class Solution {
  public:
    // Binary search on the ANSWER (candidate max-time-per-painter), same pattern as the Book
    // Allocation Problem: as the time cap increases, the number of painters needed to stay under it
    // only ever decreases (monotonic), so search for the smallest cap where that painter count
    // still fits within k.
    int minTime(vector<int>& arr, int k) {
        // code here
        long long low = *max_element(arr.begin(), arr.end()); // no painter can take less than the single longest board
        long long high = accumulate(arr.begin(), arr.end(), 0LL); // one painter doing everything

        while(low <= high) {
            long long mid = low + (high - low) / 2;
            long long reqdPainters = countPainters(arr, mid);
            if(reqdPainters > k) {
                low = mid + 1; // too many painters needed; this cap is too small, allow more time
            } else {
                high = mid - 1; // feasible with this cap; try to do even better
            }
        }
        
        return low;
    }

    // Greedily determines the minimum number of painters needed so that no painter's total time
    // exceeds maxTime: keep adding boards to the current painter's running total while it fits,
    // otherwise start a new painter.
    long long countPainters(vector<int> &arr, long long maxTime) {
        long long currTime = 0, painters = 1;
        for(int i = 0; i < arr.size(); i++) {
            if(currTime + arr[i] <= maxTime) {
                currTime += arr[i];
            } else {
                painters++;
                currTime = arr[i];
            }
        }
        return painters;
    }
};
```

---

## Example

Consider `arr = [10, 20, 30, 40]`, `k = 2` (expected `60`):

```text
low=40, high=100

mid=70: countPainters -> [10,20,30]=60<=70, then 40 needs a new painter (60+40>70) -> 2 painters
        2 > k(2)? no -> feasible -> high=69

mid=54: [10,20]=30, +30=60>54 -> new painter for 30; then +40=70>54 -> new painter for 40 -> 3 painters
        3 > 2 -> infeasible -> low=55

mid=62: [10,20,30]=60<=62, then 40 needs new painter -> 2 painters -> feasible -> high=61
mid=58: [10,20]=30,+30=60>58 -> new painter; +40=70>58 -> new painter -> 3 painters -> infeasible -> low=59
mid=60: [10,20,30]=60<=60, then 40 needs new painter (60+40>60) -> 2 painters -> feasible -> high=59
mid=59: [10,20,30]=60>59 -> new painter for 30; +40=70>59 -> new painter -> 3 painters -> infeasible -> low=60

low=60, high=59 -> loop ends
```

`minTime` returns **60**.

---

## Complexity

- **Time:** `O(n log(sum(arr) - max(arr)))` — binary search over the time-cap range, each iteration doing an `O(n)` greedy count.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
low = max(arr), high = sum(arr)
binary search:
  painters = greedy count of painters needed to keep every painter's total <= mid
  painters > k: low = mid + 1     (cap too small, need more time)
  painters <= k: high = mid - 1   (cap is enough, try smaller)
return low
```

### Key Idea

> **"Minimize the maximum share" problems (splitting boards among painters, books among students, or any similar contiguous-partition task) are almost always binary-search-on-the-answer problems — the shared skeleton is: define a monotonic "how many groups needed for this cap" function, then binary search for the smallest cap where that count fits the group budget.**

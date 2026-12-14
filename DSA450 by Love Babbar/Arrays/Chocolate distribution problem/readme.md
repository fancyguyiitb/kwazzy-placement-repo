# Chocolate Distribution Problem

## Problem

Given an array `a` where `a[i]` is the number of chocolates in packet `i`, and an integer `m` (number of students), distribute exactly `m` packets — one per student — such that the **difference between the maximum and minimum** number of chocolates given out is **minimized**. Return that minimum difference (or `-1` if there aren't even `m` packets to distribute).

Examples:

```text
a = [3, 4, 1, 9, 56, 7, 9, 12], m = 5 → 6
```

---

## Intuition

Sort the packets first. Once sorted, the optimal set of `m` packets to hand out is always a **contiguous run** of `m` values in the sorted order — picking any non-contiguous subset can only make the spread (max - min) equal or worse: skipping over a smaller sorted value to include one further away, or vice versa, never shrinks the range. So the problem reduces to: **slide a window of size `m` across the sorted array**, and find the window with the smallest `max - min` (which, since the window is sorted, is just its last element minus its first).

---

## Approach

1. **Guard**: if `m` exceeds the number of packets available (or `m <= 0`), it's impossible to give each of `m` students their own packet — return `-1`.
2. **Sort `a`** — this is what makes "smallest spread" reducible to "smallest contiguous window."
3. Slide a window of size `m` across the sorted array (`i` from `0` while `i + m - 1` stays in bounds): for each window, the max is `a[i+m-1]` and the min is `a[i]` (guaranteed since the array is sorted), so the spread is just `a[i+m-1] - a[i]`.
4. Track the minimum spread seen across all windows and return it.

---

## Code

```cpp
class Solution {
  public:
    int findMinDiff(vector<int>& a, int m) {
        // if there aren't even m packets, m students can't each get one packet at all
        if(m > (int)a.size() || m <= 0)
            return -1;

        int minimumDifference = INT_MAX;
        // Sort the array to ensure that we can find the minimum difference between the maximum and minimum chocolates in any group of m students
        sort(a.begin(), a.end());

        // Iterate through the sorted array and find the minimum difference between the maximum and minimum chocolates in any group of m students
        // Once sorted, the m packets given to students should always be a CONTIGUOUS run of m
        // sorted values — any non-contiguous choice of m packets can only have an equal or larger
        // spread, since skipping over a smaller value to include a larger one (or vice versa) never
        // shrinks max-min. So checking every contiguous window of size m is sufficient.
        for(int i = 0; i + m - 1 < a.size(); i++) {
            int currentDifference = a[i + m - 1] - a[i]; //window is sorted, so this is max - min for the window
            minimumDifference = min(minimumDifference, currentDifference);
        }
        return minimumDifference;
    }
};
```

---

## Example

Consider `a = [3, 4, 1, 9, 56, 7, 9, 12]`, `m = 5`:

```text
sorted a = [1, 3, 4, 7, 9, 9, 12, 56]

i=0: window [1,3,4,7,9]   -> a[4]-a[0] = 9-1  = 8
i=1: window [3,4,7,9,9]   -> a[5]-a[1] = 9-3  = 6
i=2: window [4,7,9,9,12]  -> a[6]-a[2] = 12-4 = 8
i=3: window [7,9,9,12,56] -> a[7]-a[3] = 56-7 = 49
```

`findMinDiff` returns **6** — the window `[3,4,7,9,9]`.

---

## Complexity

- **Time:** `O(n log n)` — dominated by the sort; the sliding window itself is `O(n)`.
- **Space:** `O(1)` extra (in-place sort).

---

## Pattern to Remember

```text
if m > n or m <= 0: return -1
sort(a)
for i in [0, n-m]:
  spread = a[i+m-1] - a[i]
  minimumDifference = min(minimumDifference, spread)
```

### Key Idea

> **Once "minimize the spread of a chosen group" is the goal, sorting first turns the search from "which subset of size m" (exponentially many choices) into "which contiguous window of size m" (only n-m+1 choices) — sortedness guarantees the optimal group is never scattered.**

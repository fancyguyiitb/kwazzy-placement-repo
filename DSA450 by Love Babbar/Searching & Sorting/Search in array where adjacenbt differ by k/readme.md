# Search in an Array Where Adjacent Elements Differ By At Most K

## Problem

Given an array `arr` where every pair of adjacent elements differs by **at most `k`**, and a target value `x`, find the index of `x` in `arr` (or `-1` if it isn't present).

Examples:

```text
arr = [4, 5, 6, 7, 6], k = 1, x = 6 → 2
arr = [20, 22, 25, 30, 27, 40], k = 5, x = 30 → 3
```

---

## Intuition

Because adjacent elements can change by **at most `k`** per step, `arr[idx]` needs *at least* `|arr[idx] - x| / k` steps to possibly reach a value as far away as `x`. That means every index closer than that many steps ahead is provably still too far off in value to equal `x` — so instead of checking one index at a time, it's safe to **jump ahead** by that computed distance, skipping over indices guaranteed not to hold `x` yet.

---

## Approach

1. Start `idx = 0`.
2. While `idx` is in bounds:
   - If `arr[idx] == x`, found it — return `idx`.
   - Otherwise, jump forward: `idx += max(1, |arr[idx] - x| / k)`. The `max(1, ...)` guarantees at least one step of progress even when the divided distance rounds down to `0` (e.g. `arr[idx]` is already close to `x` in value, but not equal) — without it, the loop could stall on the same index forever.
3. If the loop exits without finding `x`, return `-1`.

---

## Code

```cpp
class Solution {
  public:
    // Since adjacent elements differ by at most k, arr[idx] can change by at most k per step — so
    // to go from arr[idx] to a value as far away as x, at LEAST |arr[idx]-x|/k steps are needed.
    // That means every index closer than that many steps ahead is provably too close to possibly
    // equal x yet, so they're all safe to skip in one jump (max(1, ...) guarantees at least one
    // step of progress even when the divided distance rounds down to 0, e.g. arr[idx] is already
    // close to x but not equal).
    int findStepKeyIndex(vector<int>& arr, int k, int x) {
        int idx = 0;
        while(idx < arr.size()) {
            //check if the current element is equal to x
            if(arr[idx] == x)
                return idx;

            //increment the index by the absolute difference of the current element and x divided by k
            idx += max(1, abs(arr[idx] - x) / k);
        }

        return -1; //x is not found in the array
    }
};
```

---

## Example

Consider `arr = [4, 5, 6, 7, 6]`, `k = 1`, `x = 6`:

```text
idx=0: arr[0]=4 != 6. jump = max(1, |4-6|/1=2) = 2. idx=2
idx=2: arr[2]=6 == 6 -> return 2
```

`findStepKeyIndex` returns **2**.

Now consider `arr = [20, 22, 25, 30, 27, 40]`, `k = 5`, `x = 30`:

```text
idx=0: arr[0]=20 != 30. jump = max(1, |20-30|/5=2) = 2. idx=2
idx=2: arr[2]=25 != 30. jump = max(1, |25-30|/5=1) = 1. idx=3
idx=3: arr[3]=30 == 30 -> return 3
```

`findStepKeyIndex` returns **3**.

---

## Complexity

- **Time:** `O(n / avgJump)` in the best/typical case — worst case still `O(n)` (e.g. when every jump is forced down to `1`, such as when `k` is very large relative to the value differences), but often much faster in practice than a naive linear scan since large value gaps let it skip many indices at once.
- **Space:** `O(1)`.

---

## Pattern to Remember

```text
idx = 0
while idx < n:
  arr[idx] == x: return idx
  idx += max(1, |arr[idx] - x| / k)
return -1
```

### Key Idea

> **A bound on how fast a sequence can change (here, adjacent elements differ by at most `k`) turns into a bound on how many steps are needed to reach a target value — and that bound is exactly how far ahead it's safe to jump without risking skipping over the answer.**

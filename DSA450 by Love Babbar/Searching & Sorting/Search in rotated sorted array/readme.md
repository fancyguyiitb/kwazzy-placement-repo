# Search in Rotated Sorted Array

## Problem

Given a sorted array of **distinct** integers that's been rotated at some unknown pivot, and a `target`, find the target's index — or `-1` if it's not present. Must run in `O(log n)`.

Examples:

```text
nums = [4,5,6,7,0,1,2], target = 0 → 4
nums = [4,5,6,7,0,1,2], target = 3 → -1
```

---

## Intuition

A rotated sorted array splits into **two sorted segments** at the "pivot" — the index of the smallest element (where the array "wraps around"). Once that pivot is found, the problem reduces to: figure out which of the two sorted segments could contain `target`, then run an ordinary binary search on just that segment.

---

## Approach

**`search(nums, target)`:**

1. Find the pivot index via `findPivot`.
2. If `pivot == 0`, the array isn't actually rotated (or has only one element) — do a plain binary search over the whole array.
3. Otherwise, there are two sorted segments: `[0, pivot-1]` and `[pivot, n-1]`. Check whether `target` falls within the value range of the **right** segment (`nums[pivot] <= target <= nums.back()`); if so, search there. Otherwise, search the **left** segment (`[0, pivot-1]`).

**`findPivot(arr)`:** binary search for the index of the minimum element (the rotation point).

1. If `arr[0] <= arr.back()`, the array (or this single-element case) isn't rotated — the "pivot" is `0` (search the whole thing as one sorted range).
2. Otherwise, binary search: if `arr[0] <= arr[mid]`, `mid` is still within the "first" sorted run (search right, `low = mid+1`); otherwise `mid` has already wrapped into the smaller second run (search left, `high = mid-1`). Converges to the index of the minimum element.

**`find(low, high, nums, target)`:** a standard binary search restricted to `[low, high]`.

---

## Bugs found and fixed

This file had **four** distinct bugs, all confirmed by compiling and testing (20,000 randomized trials against a brute-force search, after fixing):

1. **Syntax error**: a stray backtick (`` ` ``) after a statement in `findPivot` — wouldn't compile.
2. **Infinite loop in `find`**: on a match (`nums[mid] == target`), the original code set `ans = mid` but never updated `low`/`high` and didn't return — the next loop iteration recomputed the *exact same* `mid` from the unchanged bounds, looping forever. Fixed by returning immediately on a match.
3. **Off-by-one in `search`**: the right-segment check used `target < nums.back()` (strict), which wrongly excludes the case where `target` *is* the last element — that element legitimately belongs to the right segment, but the strict check routes it to the left segment instead, where it doesn't exist, causing a false `-1`. Fixed to `target <= nums.back()`.
4. **Out-of-bounds crash for single-element arrays**: `findPivot`'s base case checked `arr[0] < arr.back()` (strict). For a single-element array, `arr[0] == arr.back()` (literally the same element), so this check fails to recognize "no rotation," falls through into the binary search, and — since `arr[0] <= arr[mid]` is trivially true with only one element — returns `pivot = arr.size()` (one past the end). `search` then reads `nums[pivot]`, an out-of-bounds access. Confirmed: `nums=[0], target=0` crashed before this fix. Fixed to `arr[0] <= arr.back()`.

---

## Code

```cpp
class Solution {
public:
    int search(vector<int>& nums, int target) {
        if(nums.empty())
            return -1;

        int n = nums.size();

        //first fiind pivot
        int pivot = findPivot(nums);

        //edge case: there is no pivot, simple BS ans
        if(pivot == 0)
            return find(0, n - 1, nums, target);

        //search towards right of pivot
        // must be <= nums.back(), not < — target could legitimately BE the last element, which is
        // still part of the right (pivot..n-1) segment; using strict < wrongly routes that case to
        // the left segment, where the target doesn't exist, causing the search to miss it entirely
        if(target >= nums[pivot] && target <= nums.back())
            return find(pivot, n - 1, nums, target);
        //else search towards left of pivot
        return find(0, pivot - 1, nums, target); 
    }

    int findPivot(vector<int> &arr) {
        //base case: no pivot
        // must be <=, not strict < — for a single-element array, arr[0] == arr.back() (same
        // element), so a strict check fails to recognize "no rotation" here, falls into the binary
        // search below, and (since arr[0] <= arr[mid] is trivially true with only one element)
        // returns pivot = arr.size() — one past the end, causing an out-of-bounds access back in
        // search() when it reads nums[pivot]. Confirmed via testing: nums=[0], target=0 crashes
        // without this fix.
        if(arr[0] <= arr.back())
            return 0;

        int low = 0, high = arr.size() - 1;
        while(low <= high) {
            int mid = low + (high - low) / 2;

            if(arr[0] <= arr[mid])
                low = mid + 1;
            else
                high = mid - 1;
        }

        return low;
    }

    int find(int low, int high, vector<int>& nums, int target) {
        while(low <= high) {
            int mid = low + (high - low) / 2;

            // must return immediately on a match: without this, low/high are never updated in the
            // match branch, so the next iteration recomputes the exact same mid from the same
            // unchanged bounds — an infinite loop that never terminates once the target is found
            if(nums[mid] == target)
                return mid;

            else if(nums[mid] < target)
                low = mid + 1;

            else
                high = mid - 1;
        }

        return -1;
    }
};
```

---

## Example

Consider `nums = [4,5,6,7,0,1,2]`, `target = 2` (the last element — the exact case that exposed bug #3):

```text
findPivot: arr[0]=4 <= arr.back()=2? no -> binary search
  low=0,high=6: mid=3, arr[0]=4<=arr[3]=7 -> low=4
  low=4,high=6: mid=5, arr[0]=4<=arr[5]=1? no -> high=4
  low=4,high=4: mid=4, arr[0]=4<=arr[4]=0? no -> high=3
  low=4 > high=3 -> loop ends, return 4
pivot = 4 (nums[4]=0, the minimum)

search: pivot != 0
  target(2) >= nums[pivot](0) && target(2) <= nums.back()(2) -> true -> search right segment
  find(4, 6, nums, 2): mid=5, nums[5]=1 < 2 -> low=6; mid=6, nums[6]=2 == 2 -> return 6
```

`search` returns **6**.

---

## Complexity

- **Time:** `O(log n)` — `findPivot` and `find` are each a single binary search.
- **Space:** `O(1)`.

---

## Pattern to Remember

```text
findPivot: binary search for the index of the minimum element (the rotation point)
search: if target's value range matches the pivot's segment (pivot..n-1), search there;
        otherwise search the other segment (0..pivot-1)
find: ordinary binary search restricted to [low, high]
```

### Key Idea

> **A rotated sorted array is just two sorted arrays glued together — finding the seam (the pivot) reduces an unfamiliar-looking search into two applications of plain binary search, as long as the boundary conditions (does the target's range include the segment's own endpoints?) are handled with inclusive comparisons, not strict ones.**

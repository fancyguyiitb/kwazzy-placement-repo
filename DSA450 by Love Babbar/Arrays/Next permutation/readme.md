# Next Permutation

## Problem

Given an array `nums` representing a permutation, rearrange it **in-place** into the **lexicographically next greater permutation**. If no such permutation exists (the array is already the highest possible permutation), rearrange it into the **lowest possible** (fully ascending) order.

Examples:

```text
nums = [1, 2, 3] → [1, 3, 2]
nums = [3, 2, 1] → [1, 2, 3]   (already the largest, wrap to the smallest)
nums = [1, 1, 5] → [1, 5, 1]
```

---

## Intuition

To get the *next* permutation (the smallest one strictly greater than the current), change as little as possible, as far to the **right** as possible:

1. Find the rightmost position where the sequence "ascends" (`nums[i] < nums[i+1]`) — call it the **pivot**. Everything to the right of the pivot is, by construction, in non-increasing order (otherwise a later ascent would have been found first).
2. That non-increasing suffix is already the **largest** possible arrangement of those elements — so no rearrangement of the suffix *alone* can produce something bigger while `nums[pivot]` stays fixed. The only way to increase the overall value is to bump `nums[pivot]` itself up to the next larger value available in the suffix, then make the suffix as *small* as possible (ascending order) to keep the overall increase minimal.
3. If no such ascent exists at all (the whole array is non-increasing), the array is already the largest permutation — wrap around to the smallest one, which is just the full reverse.

---

## Approach

1. **Find the pivot**: scan from `n-2` down to `0`, looking for the first (rightmost) `i` where `nums[i] < nums[i+1]`.
2. **No pivot found** (`pivot == -1`): the array is fully non-increasing — it's the last permutation. Reverse the whole array to get the first (smallest) permutation, and return.
3. **Find the swap target**: scan from the end (`n-1`) down to `pivot+1`, looking for the first element greater than `nums[pivot]`. Since the suffix is non-increasing, scanning from the right encounters the *smallest* values first — so the first one found that's still `> nums[pivot]` is exactly the smallest qualifying value. Swap it with `nums[pivot]`.
4. **Reverse the suffix** (`pivot+1` to the end): after the swap, the suffix is still non-increasing; reversing it makes it ascending — the smallest possible arrangement of those elements, which combined with the minimally-increased `nums[pivot]`, produces the overall next permutation.

---

## Code

```cpp
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size();
        int pivot = -1;

        // find pivot: rightmost index i where nums[i] < nums[i+1] (the rightmost "ascent"). Because
        // we scan from the right, everything strictly after `pivot` is guaranteed to be in
        // non-increasing order — that's exactly what makes the two steps below work.
        for (int i = n - 2; i >= 0; i--) {
            if(nums[i] < nums[i + 1]) {
                pivot = i;
                break;
            }
        }

        if(pivot == -1) {
            // no ascent anywhere: the whole array is the last (fully descending) permutation, so
            // wrap around to the first (fully ascending) one
            reverse(nums.begin(), nums.end());
            return;
        }

        // find the smallest element to the right of pivot that's still greater than nums[pivot].
        // Since the suffix after pivot is non-increasing, scanning it from the right (smallest
        // values first) and stopping at the first value > nums[pivot] finds exactly that smallest
        // qualifying value — this is the minimal increase to nums[pivot] that still moves forward.
        for(int i=n-1; i>pivot; i--) {
            if(nums[i] > nums[pivot]) {
                swap(nums[i], nums[pivot]);
                break;
            }
        }

        // the suffix after pivot is still non-increasing after the swap; reversing it makes it
        // ascending, which is the smallest possible arrangement of those elements — combined with
        // the minimally-increased nums[pivot], this gives the overall NEXT permutation
        reverse(nums.begin() + pivot + 1, nums.end());

        return;
    }
};
```

---

## Example

Consider `nums = [1, 3, 5, 4, 2]`:

```text
Find pivot: scan from i=3 down:
  i=3: nums[3]=4, nums[4]=2 -> 4<2? no
  i=2: nums[2]=5, nums[3]=4 -> 5<4? no
  i=1: nums[1]=3, nums[2]=5 -> 3<5? yes -> pivot=1

Suffix after pivot: [5,4,2] (non-increasing, as guaranteed)

Find swap target: scan from i=4 down to pivot+1=2:
  i=4: nums[4]=2, 2>nums[1]=3? no
  i=3: nums[3]=4, 4>3? yes -> swap(nums[3], nums[1])
  nums becomes [1,4,5,3,2]

Reverse suffix after pivot (index 2 to end): [5,3,2] -> [2,3,5]
nums becomes [1,4,2,3,5]
```

`nextPermutation` transforms `[1,3,5,4,2]` into **`[1,4,2,3,5]`** — the next lexicographically greater permutation.

---

## Complexity

- **Time:** `O(n)` — each of the three passes (find pivot, find swap target, reverse) is at most `O(n)`.
- **Space:** `O(1)` — rearranged entirely in place.

---

## Pattern to Remember

```text
find pivot = rightmost i where nums[i] < nums[i+1]
  none found -> reverse whole array (wrap to smallest permutation)
else:
  swap nums[pivot] with the smallest suffix element still > nums[pivot]
  reverse the suffix after pivot (turns it from non-increasing to ascending = smallest arrangement)
```

### Key Idea

> **The next permutation changes the smallest possible suffix by the smallest possible amount — find the rightmost point where increasing is even possible, bump it by the least amount that still counts as an increase, and make everything after that point as small as it can be (sorted ascending) to keep the overall jump minimal.**

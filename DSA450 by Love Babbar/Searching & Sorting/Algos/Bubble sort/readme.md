# Bubble Sort

## Problem

Sort an array `arr` of `n` integers in ascending order, in place.

Examples:

```text
arr = [5, 1, 4, 2, 8] → [1, 2, 4, 5, 8]
```

---

## Intuition

Repeatedly sweep through the array, swapping any adjacent pair that's out of order. Each full left-to-right sweep guarantees the **largest remaining unsorted element "bubbles" all the way to the end** — since every time it's compared against its right neighbor, it's greater (until it reaches its final position), so it keeps getting swapped rightward across the whole pass. After `i` passes, the last `i` elements are guaranteed to be in their final sorted positions, so each subsequent pass only needs to scan the remaining unsorted prefix.

---

## Approach

1. Outer loop `i` from `0` to `n-2`: one full pass per iteration.
2. Inner loop `j` from `0` to `n-i-2`: compare each adjacent pair `arr[j]`, `arr[j+1]` within the still-unsorted prefix (shrinking by `i` each pass, since the last `i` elements are already sorted from previous passes).
3. If `arr[j] > arr[j+1]`, swap them — this is what pushes the larger of the two rightward.
4. After all `n-1` passes, the array is fully sorted.

Note: this implementation always runs the full `n-1` passes, even if the array becomes fully sorted earlier. A common optimization is to track whether any swap occurred during a pass, and stop early if none did (which would make the best case `O(n)` instead of always `O(n^2)`) — not implemented here.

---

## Code

```cpp
class Solution {
    public:
        // Each full inner pass "bubbles" the largest remaining unsorted element all the way to its
        // correct position at the end of the array. After pass i, the last i elements are
        // guaranteed sorted in place, which is why each subsequent pass shrinks by i (n - i - 1).
        // NOTE: this always runs the full n-1 passes even if the array becomes sorted early — a
        // "no swaps happened this pass, stop early" flag would make it O(n) best-case instead of
        // always O(n^2), but isn't implemented here.
        void bubbleSort(int arr[], int n) {
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (arr[j] > arr[j + 1]) {
                        swap(arr[j], arr[j + 1]);
                    }
                }
            }
        }
};
```

---

## Example

Consider `arr = [5, 1, 4, 2]` (`n = 4`):

```text
Pass i=0 (j from 0 to 2):
  j=0: 5>1 -> swap -> [1,5,4,2]
  j=1: 5>4 -> swap -> [1,4,5,2]
  j=2: 5>2 -> swap -> [1,4,2,5]
  (5, the largest, has bubbled to the end)

Pass i=1 (j from 0 to 1):
  j=0: 1>4? no
  j=1: 4>2 -> swap -> [1,2,4,5]

Pass i=2 (j from 0 to 0):
  j=0: 1>2? no

Array is now [1,2,4,5], fully sorted.
```

---

## Complexity

- **Time:** `O(n^2)` in the average and worst case (nested loops, no early-exit optimization); `O(n^2)` even in the best case (already-sorted input) since this version doesn't detect and stop early.
- **Space:** `O(1)` — sorted entirely in place.

---

## Pattern to Remember

```text
for i in [0, n-1):
  for j in [0, n-i-1):
    if arr[j] > arr[j+1]: swap(arr[j], arr[j+1])
```

### Key Idea

> **Repeatedly swapping adjacent out-of-order pairs guarantees the current maximum of the unsorted region "bubbles" to the very end of that region on every single pass — which is what lets the sorted suffix grow by exactly one guaranteed-correct element per pass.**

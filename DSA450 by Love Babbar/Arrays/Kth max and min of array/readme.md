# Kth Max and Min of Array

## Problem

Given an array `arr` and an integer `k`, find the **k-th largest** and **k-th smallest** elements of the array (1-indexed: `k=1` means the largest/smallest element).

Examples:

```text
arr = [7, 10, 4, 3, 20, 15], k = 3 → kthMax = 10, kthMin = 7
```

---

## Intuition

The most direct approach is to **sort** the array and read off the `k`-th element from whichever end is needed. A heap-based approach avoids a full sort when only a handful of extreme elements matter — build a heap of the right "polarity" (max-heap for the max end, min-heap for the min end) and pop the top `k-1` times, leaving the `k`-th extreme element at the top.

---

## Approach

**`kthMax(arr, k)`:** sort `arr` in **descending** order, then the `k`-th largest is at index `k-1`.

**`kthMin(arr, k)`:** sort `arr` in **ascending** order, then the `k`-th smallest is at index `k-1`.

**`kthMaxOptimized(arr, k)`:** build a `priority_queue<int>` (C++'s default is a **max-heap**) directly from all of `arr`'s elements. Popping the top `k-1` times removes the `k-1` largest elements; whatever remains on top is the `k`-th largest.

**`kthMinOptimized(arr, k)`:** same idea, but with a **min-heap** (`priority_queue<int, vector<int>, greater<int>>`), popping `k-1` times to remove the `k-1` smallest, leaving the `k`-th smallest on top.

Note on the "Optimized" naming: building a heap from all `n` elements is itself `O(n)`, and popping `k-1` times costs `O(k log n)` — so these are only meaningfully faster than the sort-based versions when `k` is small relative to `n`. A heap that only ever holds `k` elements (discarding anything that can't be in the top-`k`) would avoid the `O(n)` heap-build cost entirely and use `O(k)` space instead of `O(n)`.

---

## Code

```cpp
class Solution {
public:
    int kthMax(vector<int> &arr, int k) {
        sort(arr.begin(), arr.end(), greater<int>()); // Sort in descending order
        return arr[k - 1]; // Return the k-th maximum element
    }
    int kthMin(vector<int> &arr, int k) {
        sort(arr.begin(), arr.end()); // Sort in ascending order
        return arr[k - 1]; // Return the k-th minimum element
    }
    int kthMaxOptimized(vector<int> &arr, int k) {
        // NOTE: building a heap from all n elements is itself O(n), and popping k-1 times is
        // O(k log n) — so this is only meaningfully "optimized" over a full sort when k is small
        // relative to n. A true k-sized min-heap (keep only the k largest seen so far) would avoid
        // the O(n) heap-build cost and use O(k) space instead of O(n).
        priority_queue<int> maxHeap(arr.begin(), arr.end()); // Create a max heap, and initialize it with the elements of the array
        for (int i = 1; i < k; ++i) {
            maxHeap.pop(); // Remove the top k-1 elements
        }
        return maxHeap.top(); // Return the k-th maximum element
    }
    int kthMinOptimized(vector<int> &arr, int k) {
        // same trade-off as kthMaxOptimized above, mirrored for the minimum end
        priority_queue<int, vector<int>, greater<int>> minHeap(arr.begin(), arr.end()); // Create a min heap
        for (int i = 1; i < k; ++i) {
            minHeap.pop(); // Remove the top k-1 elements
        }
        return minHeap.top(); // Return the k-th minimum element
    }
};
```

---

## Example

Consider `arr = [7, 10, 4, 3, 20, 15]`, `k = 3`, using `kthMaxOptimized`:

```text
maxHeap built from all elements: conceptually [20, 15, 10, 7, 4, 3] in max-heap order (top = 20)

pop 1 (i=1): remove 20 -> top is now 15
pop 2 (i=2): remove 15 -> top is now 10

maxHeap.top() = 10
```

`kthMaxOptimized` returns **10** — the 3rd largest element (`20, 15, 10, ...`).

Using `kthMinOptimized` with the same array and `k=3`:

```text
minHeap built from all elements: conceptually [3, 4, 7, 10, 15, 20] in min-heap order (top = 3)

pop 1 (i=1): remove 3 -> top is now 4
pop 2 (i=2): remove 4 -> top is now 7

minHeap.top() = 7
```

`kthMinOptimized` returns **7** — the 3rd smallest element (`3, 4, 7, ...`).

---

## Complexity

- **Time:** `kthMax`/`kthMin`: `O(n log n)` for the sort. `kthMaxOptimized`/`kthMinOptimized`: `O(n)` to build the heap from all elements, plus `O(k log n)` for the `k-1` pops — `O(n + k log n)` overall.
- **Space:** `O(1)` extra for the sort-based versions (in-place sort); `O(n)` for the heap-based versions (the heap holds a copy of every element).

---

## Pattern to Remember

```text
kth largest: max-heap (or descending sort), pop/skip k-1 times, take the next one
kth smallest: min-heap (or ascending sort), pop/skip k-1 times, take the next one
```

### Key Idea

> **"k-th extreme element" is naturally a heap problem — a heap keeps the current extreme at the top in `O(log n)` per operation, so removing the `k-1` most extreme elements one at a time directly exposes the `k`-th. The trade-off is that a heap built from the entire array only pays off over a full sort when `k` is small; a size-bounded heap (holding only `k` candidates) is the fully optimized version.**

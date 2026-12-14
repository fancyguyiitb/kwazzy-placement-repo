# Heap Sort

## Problem

Sort an array `arr` of `n` integers in ascending order, in place.

Examples:

```text
arr = [12, 11, 13, 5, 6, 7] → [5, 6, 7, 11, 12, 13]
```

---

## Intuition

A **max-heap** stored in an array (where node `i`'s children are at `2i+1` and `2i+2`) always has its largest element at the root (index `0`). Heap sort exploits this in two phases: first build a max-heap out of the whole array, then repeatedly pull the maximum (the root) off and place it at the end of the still-unsorted region — this is essentially **selection sort**, but using a heap to find the maximum in `O(log n)` instead of scanning in `O(n)`.

---

## Approach

**Phase 1 — build the heap (`heapSort`, first loop):**

Indices `n/2` through `n-1` are all **leaves** (they have no children within array bounds), so they're already trivially valid single-node heaps. Only indices `n/2 - 1` down to `0` need to be actively heapified — and processing them in **decreasing** index order guarantees that by the time any node is heapified, both of its subtrees are already valid max-heaps (since all higher-index nodes were processed first).

**Phase 2 — repeated extraction (`heapSort`, second loop):**

While there's more than one element left in the unsorted region (tracked by `size`):
1. Swap the root (`arr[0]`, the current maximum) with the last element of the unsorted region (`arr[size-1]`) — this places the maximum in its final sorted position.
2. Shrink the unsorted region: `size--`.
3. Re-heapify from the root (`heapify(arr, size, 0)`) — the swap just placed a potentially-out-of-place element at the root, so sift it back down to restore the max-heap property over the (now smaller) unsorted region.

**`heapify(arr, n, i)`:** sifts the element at index `i` down into its correct position, assuming both of its subtrees are already valid max-heaps (only node `i` itself might currently violate the heap property).

1. Find the largest among `arr[i]`, its left child (`2i+1`), and its right child (`2i+2`), among those that exist within bounds (`< n`).
2. If that largest isn't `i` itself, swap `arr[i]` with the largest child, then recursively `heapify` at the child's index (the violation may have just moved further down).

---

## Code

```cpp
class Solution {
  public:
    // Function to sort an array using Heap Sort.
    void heapSort(vector<int>& arr) {
        // Phase 1: build a max-heap in place. Indices n/2..n-1 are all leaves (no children within
        // bounds), so they're already trivially valid heaps — only n/2-1 down to 0 need heapifying,
        // and processing them in decreasing index order guarantees each node's children are already
        // valid sub-heaps by the time it's heapified.
        int n = arr.size();
        for(int i = n / 2 - 1; i >= 0; i--) {
            heapify(arr, n, i);
        }

        // Phase 2: repeatedly swap the max (root) to the end of the still-unsorted region, shrink
        // that region by one, and re-heapify the root — this is exactly "selection sort using a
        // heap to find the max in O(log n) instead of O(n)".
        int size = n;
        while(size > 1) {
            //swap the first element with the last element
            swap(arr[0], arr[size - 1]);
            size--;
            heapify(arr, size, 0); //build max heap again for the reduced size
        }
    }

    // Sift the element at index i DOWN into its correct position, assuming both of its subtrees
    // (rooted at 2i+1 and 2i+2) are already valid max-heaps — only the node at i itself might be
    // out of place.
    void heapify(vector<int> &arr, int n, int i) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if(left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        if(right < n && arr[right] > arr[largest]) {
            largest = right;
        }

        if(largest != i) {
            swap(arr[i], arr[largest]);
            heapify(arr, n, largest);
        }
    }
};
```

---

## Example

Consider `arr = [4, 10, 3, 5, 1]` (`n = 5`):

```text
Build heap: heapify indices n/2-1=1 down to 0
  heapify(i=1): left=3(5), right=4(1); largest child=5>arr[1]=10? no -> arr[1]=10 stays largest, no swap
  heapify(i=0): left=1(10), right=2(3); 10>4 -> largest=1; 3>10? no -> swap arr[0],arr[1]
                arr becomes [10,4,3,5,1]; recurse heapify(1): left=3(5),right=4(1); 5>4->largest=3;
                swap arr[1],arr[3] -> [10,5,3,4,1]

Heap built: [10,5,3,4,1]

size=5: swap arr[0],arr[4] -> [1,5,3,4,10]; size=4; heapify(size=4,i=0):
  left=1(5),right=2(3); 5>1->largest=1; swap -> [5,1,3,4,10]; heapify(1,n=4): left=3(4); 4>1->largest=3;
  swap -> [5,4,3,1,10]

size=4: swap arr[0],arr[3] -> [1,4,3,5,10]; size=3; heapify(size=3,i=0):
  left=1(4),right=2(3); 4>1->largest=1; swap -> [4,1,3,5,10]

size=3: swap arr[0],arr[2] -> [3,1,4,5,10]; size=2; heapify(size=2,i=0):
  left=1(1); 1>3? no -> no swap

size=2: swap arr[0],arr[1] -> [1,3,4,5,10]; size=1; loop ends (size>1 false)
```

Final `arr = [1, 3, 4, 5, 10]` — fully sorted.

---

## Complexity

- **Time:** `O(n log n)` — building the heap is `O(n)` (amortized, tighter bound than the naive `O(n log n)`), and each of the `n-1` extractions costs `O(log n)` to re-heapify.
- **Space:** `O(1)` extra (sorted in place); `O(log n)` recursion stack for `heapify`.

---

## Pattern to Remember

```text
build max-heap: for i from n/2-1 downto 0: heapify(arr, n, i)
extract repeatedly: while size > 1:
  swap(arr[0], arr[size-1]); size--; heapify(arr, size, 0)
```

### Key Idea

> **A max-heap's defining property — the largest element is always at the root — is exactly what turns "repeatedly find and remove the max" (selection sort's core operation) from an `O(n)` scan into an `O(log n)` heap operation, which is the entire source of heap sort's speedup over plain selection sort.**

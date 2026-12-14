# Convert Array to a Max Heap

## Problem

Given an array, rearrange it in-place so it satisfies the **max-heap property**: every parent node is `>=` both its children.

Using 0-indexed array-as-tree mapping: for node `i`, left child is `2i+1`, right child is `2i+2`, parent is `(i-1)/2`.

Examples:

```text
arr = [4, 10, 3, 5, 1] → [10, 5, 3, 4, 1]   (one valid max-heap arrangement)
```

---

## Intuition

A single-element array is trivially a heap. If both children subtrees of a node are already valid max-heaps, we can fix the node itself by **sinking** it down: compare it with its children, swap with the larger child if it violates the heap property, and repeat at the new position — this is `heapify`.

So: **all leaf nodes are already valid heaps** (no children to violate). Working **backward from the last non-leaf node up to the root**, and heapifying each one, guarantees that by the time we heapify node `i`, both its children subtrees are already valid heaps — which is exactly the precondition `heapify` needs.

The last non-leaf node is at index `n/2 - 1` (its children `2i+1, 2i+2` are the last nodes still in range).

---

## Approach

**`heapify(arr, n, i)`** — fix a possible violation at index `i`, assuming its children subtrees are already valid heaps:

1. Assume `largest = i`.
2. Compare with `left = 2i+1` and `right = 2i+2` (if within bounds `n`); track whichever child is larger, updating `largest`.
3. If `largest != i` (a child was bigger than the parent):
   - Swap `arr[i]` and `arr[largest]`.
   - Recursively `heapify` at `largest` — the swapped-down value may still violate the heap property further down.

**`buildHeap(arr)`:**

1. `n = arr.size()`.
2. For `i` from `n/2 - 1` down to `0`, call `heapify(arr, n, i)`.
3. Iterating backward from the last non-leaf to the root ensures each node's children are already valid heaps before it's heapified.

---

## Code

```cpp
class Solution {
  public:
    void buildHeap(vector<int>& arr) {
        int n = arr.size();
        // since leaf nodes are already heaps, we start with the last non-leaf node and go up
        for(int i = n/2 - 1; i >= 0; i--) {
            heapify(arr, n, i);
        }
    }

    void heapify(vector<int>& arr, int n, int i) {
        int largest = i;
        int left = 2*i + 1;
        int right = 2*i + 2;

        if(left < n && arr[left] > arr[largest])
            largest = left;
        if(right < n && arr[right] > arr[largest])
            largest = right;

        if(largest != i) {
            swap(arr[i], arr[largest]);
            heapify(arr, n, largest);
        }
    }
};
```

---

## Example

Consider `arr = [4, 10, 3, 5, 1]` (`n = 5`, last non-leaf = `5/2 - 1 = 1`):

```text
i=1: node=10, left=arr[3]=5, right=arr[4]=1
     largest stays 1 (10 already biggest) → no change
     arr = [4, 10, 3, 5, 1]

i=0: node=4, left=arr[1]=10, right=arr[2]=3
     10 > 4 → largest=1
     swap arr[0], arr[1] → arr = [10, 4, 3, 5, 1]
     heapify(arr, 5, 1): node=4, left=arr[3]=5, right=arr[4]=1
        5 > 4 → largest=3
        swap arr[1], arr[3] → arr = [10, 5, 3, 4, 1]
        heapify(arr, 5, 3): index 3 is a leaf (no children in range) → done
```

Final heap → **[10, 5, 3, 4, 1]** — every parent `>=` its children.

---

## Complexity

- **Time:** `O(n)` — despite each `heapify` call looking like `O(log n)`, most nodes are near the bottom of the tree where sink depth is small; summed across all nodes this totals `O(n)`, not `O(n log n)`.
- **Space:** `O(log n)` — recursion stack depth of `heapify` (tree height).

---

## Pattern to Remember

```text
leaf nodes → already valid heaps (base case)
for i from last non-leaf down to root:
    heapify(i) → sink i down, swapping with the larger child until it settles
```

### Key Idea

> **Heapify bottom-up from the last non-leaf node — by the time you reach any node, its subtrees are already valid heaps, so one sink pass per node suffices, giving O(n) total.**

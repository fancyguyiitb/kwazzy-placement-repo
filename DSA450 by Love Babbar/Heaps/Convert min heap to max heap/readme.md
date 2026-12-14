# Convert Min Heap to Max Heap

## Problem

Given an array representing a valid **min-heap**, rearrange it in-place so it becomes a valid **max-heap**.

Examples:

```text
arr = [3, 5, 9, 6, 8, 20, 10, 12, 18, 9]  (min-heap)
→ some valid max-heap array containing the same elements
```

---

## Intuition

A min-heap array has no exploitable ordering beyond "every parent `<=` its children" — that property is actively wrong for what we want (max-heap needs parent `>=` children). There's no clever local swap that fixes it faster than just rebuilding.

The values themselves don't need to change — only their heap-property relationship does. So: treat the array as **just a bag of values** and run the same **bottom-up `heapify`** used to [build a max-heap from any array](../Array%20to%20maxHeap/readme.md), completely ignoring that it happened to already be a min-heap.

---

## Approach

1. Same as building a max-heap from scratch: for `i` from `n/2 - 1` (last non-leaf) down to `0`, call `heapify(arr, n, i)`.
2. `heapify(arr, n, i)`:
   - Compare node `i` with `left = 2i+1` and `right = 2i+2` (bounded by `n`).
   - If a child is larger, swap it into `i`'s position and recursively `heapify` at the child's old position — it may still violate the max-heap property further down.
3. After processing every non-leaf node bottom-up, `arr` is a valid max-heap.

The original min-heap structure is irrelevant to this process — it's exactly the array-to-max-heap algorithm applied to whatever array is handed in.

---

## Code

```cpp
class Solution {
  public:
    void convertMinToMax(vector<int>& arr) {
        // since leaf nodes are already heaps, we start with the last non-leaf node and go up
        int n = arr.size();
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

> **Note:** the original source compares against a bare `size` inside `heapify`, which is never declared anywhere in the class (not a parameter, not a member) — that's a compile error. It should be `n`, the parameter already passed in for exactly this bound check, as fixed above.

---

## Example

Consider `arr = [3, 5, 4, 8, 6]` (a valid min-heap, `n=5`, last non-leaf = `5/2-1 = 1`):

```text
i=1: node=5, left=arr[3]=8, right=arr[4]=6
     8 > 5 → largest=3
     swap arr[1],arr[3] → arr = [3, 8, 4, 5, 6]
     heapify(arr,5,3): index 3 is a leaf (children out of range) → done

i=0: node=3, left=arr[1]=8, right=arr[2]=4
     8 > 3 → largest=1
     swap arr[0],arr[1] → arr = [8, 3, 4, 5, 6]
     heapify(arr,5,1): node=3, left=arr[3]=5, right=arr[4]=6
        6 > 3 → largest=4
        swap arr[1],arr[4] → arr = [8, 6, 4, 5, 3]
        heapify(arr,5,4): index 4 is a leaf → done
```

Final heap → **[8, 6, 4, 5, 3]** — every parent `>=` its children.

---

## Complexity

- **Time:** `O(n)` — bottom-up heapify over all nodes is linear in array size (same proof as building a max-heap from an unsorted array).
- **Space:** `O(log n)` — recursion stack depth of `heapify` (tree height); sorted in-place, no extra array.

---

## Pattern to Remember

```text
ignore that the array is currently a min-heap — treat it as a plain array
bottom-up heapify (last non-leaf → root) → valid max-heap, O(n)
```

### Key Idea

> **A heap's array carries no reorderable structure beyond its own property, so converting min-heap → max-heap is just "run the standard O(n) build-max-heap algorithm" — no min-heap-specific logic needed.**

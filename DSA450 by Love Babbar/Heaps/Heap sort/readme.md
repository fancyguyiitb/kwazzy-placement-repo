# Heap Sort

## Problem

Sort an array **in increasing order** using the Heap Sort algorithm.

Examples:

```text
arr = [4, 10, 3, 5, 1] → [1, 3, 4, 5, 10]
```

---

## Intuition

Build the array into a **max-heap** (see [Array to maxHeap](../Array%20to%20maxHeap/readme.md)) — then the largest element always sits at the root, index `0`.

Repeatedly:

- Swap the root (current max) with the **last element of the active heap region**.
- Shrink the heap by one (that last position now holds a correctly-placed, sorted value and is excluded from further heap operations).
- Re-heapify the root of the shrunken heap to restore the max-heap property.

Doing this `n-1` times places every element in its final sorted position, from largest to smallest, without needing any extra array — it's sorted **in-place**.

---

## Approach

1. **Build max-heap:** for `i` from `n/2 - 1` down to `0`, call `heapify(arr, n, i)` (same as building a max-heap from scratch).
2. **Extract max repeatedly:**
   - `size = n`.
   - While `size > 1`:
     - Swap `arr[0]` (current max) with `arr[size-1]` (last position of the active heap) — this places the max in its final sorted slot.
     - Decrement `size` (shrink the heap, excluding the now-placed element).
     - `heapify(arr, size, 0)` — restore the max-heap property for the reduced heap.
3. After the loop, `arr` is sorted ascending.

`heapify(arr, n, i)` is the same sink operation as in building the heap: compare node `i` with its children within bounds `n`, swap with the larger if it violates the max-heap property, and recurse down.

---

## Code

```cpp
class Solution {
  public:
    // Function to sort an array using Heap Sort.
    void heapSort(vector<int>& arr) {
        int n = arr.size();
        // convert the array into maxHeap
        for(int i = n/2 - 1; i >= 0; i--) {
            heapify(arr, n, i);
        }

        // move the largest element to the end, and decrement size of heap
        int size = n;
        while(size > 1) {
            swap(arr[0], arr[size - 1]);
            size--;

            // heapify the reduced heap
            heapify(arr, size, 0);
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

Consider `arr = [4, 10, 3, 5, 1]`:

```text
Build max-heap → [10, 5, 3, 4, 1]

size=5: swap arr[0],arr[4] → [1, 5, 3, 4, 10], size=4
        heapify(arr,4,0): 5>1 → swap → [5, 1, 3, 4, 10]
                            heapify(1): 4>1 → swap → [5, 4, 3, 1, 10]
        arr = [5, 4, 3, 1, 10]

size=4: swap arr[0],arr[3] → [1, 4, 3, 5, 10], size=3
        heapify(arr,3,0): 4>1 → swap → [4, 1, 3, 5, 10]
        arr = [4, 1, 3, 5, 10]

size=3: swap arr[0],arr[2] → [3, 1, 4, 5, 10], size=2
        heapify(arr,2,0): 1<3 → no change
        arr = [3, 1, 4, 5, 10]

size=2: swap arr[0],arr[1] → [1, 3, 4, 5, 10], size=1
        loop ends (size==1)
```

Answer → **[1, 3, 4, 5, 10]**.

---

## Complexity

- **Time:** `O(n log n)` — `O(n)` to build the initial heap, then `n-1` extractions each doing `O(log n)` heapify work.
- **Space:** `O(log n)` — recursion stack depth of `heapify`; sorting happens in-place (no extra array).

---

## Pattern to Remember

```text
build max-heap → O(n)
while heap size > 1:
    swap root (max) with last active slot → max is now sorted
    shrink heap size by 1
    heapify(0) on the shrunken heap → restore max-heap property
```

### Key Idea

> **Repeatedly pull the max off a max-heap into the shrinking tail of the array → in-place O(n log n) sort with no extra memory.**

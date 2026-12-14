# Merge Two Binary Max Heaps

## Problem

Given two arrays `a` and `b`, each representing a valid **binary max-heap**, merge them into a single array representing one binary max-heap containing all elements of both.

Examples:

```text
a = [10, 5, 6, 2], b = [12, 4, 5]
→ some valid max-heap array containing {10,5,6,2,12,4,5}, e.g. [12,10,6,5,4,5,2] ... [order not unique]
```

---

## Intuition

A max-heap array has no special ordering beyond the parent `>=` children property — there's no way to merge two heap arrays by simple interleaving and still guarantee that property holds.

But: **concatenating** the two arrays gives an array containing all the right elements, and [any array can be turned into a valid max-heap in O(n)](../Array%20to%20maxHeap/readme.md) via bottom-up `heapify`. So the merge is just concatenate-then-heapify — no need to reason about the two heaps' internal structure at all.

---

## Approach

1. Create `merged`, sized `a.size() + b.size()`.
2. Copy all of `a` into the front of `merged`, then all of `b` right after.
3. Run the standard bottom-up `buildHeap` on `merged`: for `i` from `n/2 - 1` down to `0`, `heapify(merged, n, i)`.
4. Return `merged` — now a valid max-heap.

This is the same `heapify`/`buildHeap` logic as [Array to maxHeap](../Array%20to%20maxHeap/readme.md), just applied to the concatenated array.

---

## Code

```cpp
class Solution {
  public:
    vector<int> mergeHeaps(vector<int>& a, vector<int>& b) {
        // brute: use a maxheap data structure to merge the two heaps
        // optimal: merge the two arrays and then build a maxheap from the merged array
        int n = a.size();
        int m = b.size();
        vector<int> merged(n + m);
        for(int i = 0; i < n; i++) {
            merged[i] = a[i];
        }
        for(int i = 0; i < m; i++) {
            merged[n + i] = b[i];
        }
        buildHeap(merged);
        return merged;
    }

    void buildHeap(vector<int>& arr) {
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

> **Note:** the original source has `buildHeap` reading a bare `n` that isn't a parameter or member of that function — it only compiles because `mergeHeaps`'s local `int n = a.size()` happens to be in scope in that file, but it silently uses `a.size()` instead of `merged.size()` as the heap bound, which is wrong whenever `b` isn't empty. The snippet above fixes it by computing `n = arr.size()` inside `buildHeap`.

---

## Example

Consider `a = [10, 5]`, `b = [12, 4]`:

```text
merged = [10, 5, 12, 4]   (n=4, last non-leaf = 4/2-1 = 1)

i=1: node=5, left=arr[3]=4 (right out of range)
     4 < 5 → no change

i=0: node=10, left=arr[1]=5, right=arr[2]=12
     12 > 10 → largest=2
     swap arr[0],arr[2] → merged = [12, 5, 10, 4]
     heapify(merged,4,2): index 2 is a leaf-ish position (children 5,6 out of range) → done
```

Final heap → **[12, 5, 10, 4]** — root `12` is the max, and every parent `>=` its children.

---

## Complexity

- **Time:** `O(n + m)` — `O(n+m)` to concatenate, plus `O(n+m)` to build the heap (bottom-up heapify is linear in array size).
- **Space:** `O(log(n+m))` — recursion stack of `heapify`; the output array itself is required output, not extra space.

---

## Pattern to Remember

```text
concatenate a and b → merged
buildHeap(merged)   → bottom-up heapify, O(n+m)
```

### Key Idea

> **A heap array carries no exploitable structure beyond parent >= children, so merging two heaps is just concatenate + rebuild — reuse the same O(n) buildHeap rather than any heap-specific merge logic.**

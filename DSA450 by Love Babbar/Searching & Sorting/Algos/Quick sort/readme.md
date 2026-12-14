# Quick Sort

## Problem

Sort the subrange `arr[start..end]` in ascending order, in place.

Examples:

```text
arr = [10, 80, 30, 90, 40, 50, 70], start=0, end=6 → [10, 30, 40, 50, 70, 80, 90]
```

---

## Intuition

**Divide and conquer, but the "divide" step does the real work**: partition the array around a chosen pivot so that every element smaller than the pivot ends up to its left, and every element larger ends up to its right — the pivot itself lands in its exact final sorted position in the process. Recursively apply the same partitioning to each side. Unlike merge sort, there's no separate "merge" step needed afterward: once partitioned, the left and right sides never need to interleave with each other again, since everything on the left is already guaranteed smaller than everything on the right.

---

## Approach

**`quickSort(arr, start, end)`:**

1. Base case: `start >= end` (0 or 1 elements) — trivially sorted.
2. Partition the range, getting back `pivotIndex` — the pivot's final, correct position.
3. Recursively sort the left part (`start` to `pivotIndex - 1`) and the right part (`pivotIndex + 1` to `end`) — the pivot itself is excluded, since it's already in place.

**`partition(arr, start, end)`:** the **Lomuto partition scheme**, using the last element as the pivot.

1. `pivot = arr[end]`.
2. `i` tracks the boundary of "everything confirmed `< pivot` so far," starting one before `start` (`i = start - 1`, meaning that region is initially empty).
3. Scan `j` from `start` to `end - 1`: whenever `arr[j] < pivot`, extend the boundary (`i++`) and swap `arr[i]` with `arr[j]` — this moves the newly-found smaller element into the next available slot just past the boundary.
4. After the scan, everything in `arr[start..i]` is `< pivot`, and everything in `arr[i+1..end-1]` is `>= pivot`. Swap the pivot (currently at `arr[end]`) into `arr[i+1]` — its correct final position, with smaller elements to its left and larger-or-equal elements to its right.
5. Return `i + 1`, the pivot's final index.

---

## Code

```cpp
class Solution {
  public:
    // Divide and conquer: partition around a pivot so everything smaller ends up to its left and
    // everything larger to its right (the pivot itself lands in its final sorted position), then
    // recursively sort each side independently — unlike merge sort, there's no merge step needed
    // afterward, since partitioning already guarantees the two sides never need to interleave.
    void quickSort(vector<int> &arr, int start, int end) {
        if(start >= end) // 0 or 1 elements are trivially sorted
            return;

        int pivotIndex = partition(arr, start, end);
        // Recursively sort the left and right subarrays
        quickSort(arr, start, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, end);
    }

    // Lomuto partition scheme: scan left to right, maintaining the invariant that everything in
    // arr[start..i] is already known to be < pivot. Each time a smaller element is found, it's
    // swapped into the next slot just past that boundary, extending it by one.
    int partition(vector<int> &arr, int start, int end) {
        int pivot = arr[end]; // Choose the last element as the pivot
        int i = start - 1; // boundary: arr[start..i] are all < pivot so far

        for(int j = start; j < end; j++) {
            if(arr[j] < pivot) {
                i++;
                swap(arr[i], arr[j]); // Swap if the current element is smaller than the pivot
            }
        }
        swap(arr[i + 1], arr[end]); // Place the pivot in the correct position
        return i + 1; // Return the index of the pivot
    }
};
```

---

## Example

Consider `arr = [10, 80, 30, 90, 40]`, `partition(arr, 0, 4)` (pivot = `arr[4] = 40`):

```text
i=-1
j=0: arr[0]=10 < 40 -> i=0, swap(arr[0],arr[0]) (no-op)        arr=[10,80,30,90,40]
j=1: arr[1]=80 < 40? no
j=2: arr[2]=30 < 40 -> i=1, swap(arr[1],arr[2])                arr=[10,30,80,90,40]
j=3: arr[3]=90 < 40? no

swap(arr[i+1]=arr[2], arr[4]) -> places pivot (40) at index 2   arr=[10,30,40,90,80]
return i+1 = 2
```

`partition` returns `2`, with `arr = [10, 30, 40, 90, 80]` — `40` (the pivot) is now in its correct sorted position, with `[10,30]` (all smaller) to its left and `[90,80]` (all `>=`) to its right. `quickSort` then recurses on `[10,30]` (indices `0-1`) and `[90,80]` (indices `3-4`) independently.

---

## Complexity

- **Time:** `O(n log n)` average case; `O(n^2)` worst case (e.g. an already-sorted array with this last-element pivot choice, which produces maximally unbalanced partitions).
- **Space:** `O(log n)` average recursion stack depth; `O(n)` worst case (unbalanced partitions).

---

## Pattern to Remember

```text
quickSort(start, end):
  if start >= end: return
  p = partition(start, end)
  quickSort(start, p-1); quickSort(p+1, end)

partition (Lomuto): pivot = arr[end]
  i = start-1
  for j in [start, end): if arr[j] < pivot: i++; swap(arr[i], arr[j])
  swap(arr[i+1], arr[end])
  return i+1
```

### Key Idea

> **Quick sort's divide step does all the real work — partitioning doesn't just split the array, it fully resolves the pivot's final position and guarantees the two resulting halves can be sorted completely independently, with no merge step ever needed, unlike merge sort where the conquer step defers all the real work to merging.**

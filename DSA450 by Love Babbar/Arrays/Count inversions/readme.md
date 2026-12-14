# Count Inversions

## Problem

Given an array `arr`, count the number of **inversions** — pairs of indices `(i, j)` with `i < j` but `arr[i] > arr[j]` (i.e. pairs that are "out of order").

Examples:

```text
arr = [2, 4, 1, 3, 5] → 3   ((2,1), (4,1), (4,3))
arr = [1, 2, 3, 4, 5] → 0   (already sorted, no inversions)
```

---

## Intuition

A brute-force check of every pair is `O(n^2)`. **Merge sort** naturally speeds this up: split the array in half, recursively sort (and count inversions within) each half, then merge them back together. The key insight is in the merge step — once both halves `[start, mid]` and `[mid+1, end]` are individually sorted, comparing their fronts tells you a lot at once: if `arr[i] > arr[j]` (left-half element bigger than right-half element), then since the left half is sorted, **every** remaining element from `arr[i]` to `arr[mid]` is also `>= arr[i] > arr[j]` — so all of them form an inversion with `arr[j]`, counted in a single `O(1)` step instead of comparing one at a time.

---

## Approach

**`mergeSort(arr, start, end, count)`:** standard merge sort recursion.

1. Base case: `start >= end` (0 or 1 element) → nothing to do.
2. Recursively sort `[start, mid]` and `[mid+1, end]` — this also accumulates any inversions found within each half.
3. Call `merge(arr, start, mid, end, count)` to merge the two sorted halves back together, counting cross-half inversions along the way.

**`merge(arr, start, mid, end, count)`:**

1. Two pointers `i = start` (left half) and `j = mid+1` (right half) walk their respective sorted halves.
2. While both halves have elements left:
   - If `arr[i] <= arr[j]`: no inversion — take `arr[i]` into the merged result, advance `i`.
   - If `arr[i] > arr[j]`: this is an inversion, and because the left half `[start, mid]` is already sorted, **every** element from `arr[i]` through `arr[mid]` is also `> arr[j]` — so `count += mid - i + 1` accounts for all of them in one step. Take `arr[j]` into the merged result, advance `j`.
3. Copy whatever's left of either half (no more inversions possible there — those remaining elements were already compared, or the other half is exhausted).
4. Copy the merged `temp` back into `arr[start..end]`.

---

## Code

```cpp
class Solution {
  public:
    int inversionCount(vector<int> &arr) {
        int count = 0;
        mergeSort(arr, 0, arr.size() - 1, count);
        return count;
    }

    // standard merge sort, with inversion counting piggybacked onto the merge step; both halves are
    // sorted recursively first, so by the time merge() runs, [start,mid] and [mid+1,end] are each
    // individually sorted, making it possible to count cross-half inversions in O(1) per comparison
    void mergeSort(vector<int> &arr, int start, int end, int &count) {
        if(start >= end)
            return;

        int mid = start + (end - start) / 2;
        mergeSort(arr, start, mid, count);
        mergeSort(arr, mid + 1, end, count);
        merge(arr, start, mid, end, count);
    }

    void merge(vector<int> &arr, int start, int mid, int end, int &count) {
        int i = start, j = mid + 1;
        vector<int> temp;
        while(i <= mid && j <= end) {
            if(arr[i] <= arr[j]) {
                temp.push_back(arr[i]);
                ++i;
            }
            else {
                // since [start,mid] is already sorted, arr[i] > arr[j] means EVERY remaining element
                // from arr[i] to arr[mid] is also > arr[j] (they're all >= arr[i]) — so all of them
                // form an inversion with arr[j] in the original array, counted here in one step
                // instead of one comparison at a time
                count += mid - i + 1; // since arr[i] > arr[j], all elements from arr[i] to arr[mid] will form inversions with arr[j]
                temp.push_back(arr[j]);
                ++j;
            }
        }

        // Copy remaining elements from the left subarray
        while(i <= mid) {
            temp.push_back(arr[i]);
            ++i;
        }
        // Copy remaining elements from the right subarray
        while(j <= end) {
            temp.push_back(arr[j]);
            ++j;
        }

        for(int k=0; k < temp.size(); k++)
            arr[start + k] = temp[k];
    }

};
```

---

## Example

Consider `arr = [2, 4, 1, 3, 5]` (`n = 5`, expected inversions: `3`):

```text
Split into [2,4] and [1,3,5]; both get recursively merge-sorted first (no inversions within either
sorted half individually contributes here since [2,4] and [1,3,5] are each already sorted going in).

merge([2,4], [1,3,5]):
  i=0(val=2), j=0(val=1): 2>1 -> inversion! count += mid-i+1 = (1-0+1)=2 (elements 2,4 both > 1)
                            take 1, j++             count=2
  i=0(val=2), j=1(val=3): 2<=3 -> take 2, i++                              count=2
  i=1(val=4), j=1(val=3): 4>3 -> inversion! count += mid-i+1 = (1-1+1)=1 (element 4 > 3)
                            take 3, j++             count=3
  i=1(val=4), j=2(val=5): 4<=5 -> take 4, i++ (i now past mid)             count=3
  remaining right: take 5

merged = [1,2,3,4,5], count=3
```

`inversionCount` returns **3** — matching the pairs `(2,1)`, `(4,1)`, `(4,3)`.

---

## Complexity

- **Time:** `O(n log n)` — same recurrence as merge sort (`T(n) = 2T(n/2) + O(n)`), since inversion counting adds only `O(1)` extra work per merge comparison.
- **Space:** `O(n)` for the `temp` buffer used during merging (plus `O(log n)` recursion stack).

---

## Pattern to Remember

```text
mergeSort(start, end):
  recursively sort [start,mid] and [mid,end]
  merge them, and whenever arr[i] > arr[j] during the merge:
    count += (mid - i + 1)   // every element from i to mid is also > arr[j]
```

### Key Idea

> **Whenever a divide-and-conquer sort already has to compare elements across two sorted halves, that comparison can be "taxed" for free extra information — here, a single `arr[i] > arr[j]` check during merging reveals not just one inversion but an entire contiguous block of them at once, since sortedness guarantees everything after `arr[i]` in its half is also bigger than `arr[j]`.**

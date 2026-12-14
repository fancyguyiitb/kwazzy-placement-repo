# Merge Sort

## Problem

Sort an array `arr` (or the subrange `[l, r]` of it) in ascending order.

Examples:

```text
arr = [5, 1, 4, 2, 8] → [1, 2, 4, 5, 8]
```

---

## Intuition

**Divide and conquer**: a range of size `1` is trivially sorted. A larger range can be sorted by splitting it into two halves, recursively sorting each half independently, and then **merging** the two now-sorted halves back together — merging two sorted sequences into one sorted sequence is a simple linear-time operation (always take the smaller of the two current fronts).

---

## Approach

**`mergeSort(arr, l, r)`:**

1. Base case: `l >= r` (0 or 1 elements in the range) — already sorted, nothing to do.
2. Split at `mid = l + (r-l)/2`.
3. Recursively sort the left half `[l, mid]` and the right half `[mid+1, r]`.
4. Merge the two sorted halves via `merge(arr, l, mid, r)`.

**`merge(arr, l, mid, r)`:** merges the two already-sorted adjacent ranges `arr[l..mid]` and `arr[mid+1..r]` into one sorted range.

1. Two pointers, `i = l` (into the left half) and `j = mid+1` (into the right half), and a `temp` buffer.
2. While both halves still have unmerged elements: compare `arr[i]` and `arr[j]`, append whichever is smaller (or `arr[i]` on a tie, to keep the merge stable) to `temp`, and advance that pointer.
3. Once one half is exhausted, copy whatever's left of the *other* half directly into `temp` — only one of these two cleanup loops ever does anything, since the main loop only stops when one side runs out.
4. Copy `temp` back into `arr[l..r]` (note the index translation: `temp` is 0-indexed, but it represents the range starting at `l`, so `temp[k]` goes to `arr[l+k]`).

A temporary buffer is necessary here — merging two ranges of the same array in place, writing directly back into `arr[l..]` as you go, risks overwriting values from one half that are still needed for comparison from the other half.

---

## Code

```cpp
class Solution {
    public:
        // Divide and conquer: recursively sort the left half [l, mid] and right half [mid+1, r]
        // independently, then merge the two now-sorted halves back together.
        void mergeSort(vector<int> &arr, int l, int r) {
            if(l >= r) return; // 0 or 1 elements are trivially already sorted
            int mid = l + (r - l) / 2;
            mergeSort(arr, l, mid);
            mergeSort(arr, mid + 1, r);
            merge(arr, l, mid, r);
        }

        // Merges two ALREADY-SORTED adjacent ranges arr[l..mid] and arr[mid+1..r] into one sorted
        // range, using a temporary buffer (can't merge safely in place without one, since writing
        // into arr[l..] would overwrite values still needed from either half).
        void merge(vector<int> &arr, int l, int mid, int r) {
            vector<int> temp;
            int i = l, j = mid + 1;
            while(i <= mid && j <= r) {
                if(arr[i] <= arr[j]) {
                    temp.push_back(arr[i]);
                    i++;
                } else {
                    temp.push_back(arr[j]);
                    j++;
                }
            }
            // copy whatever's left of either half — at most one of these two loops does anything,
            // since the main merge loop above only stops once one side is fully exhausted
            while(i <= mid) {
                temp.push_back(arr[i]);
                i++;
            }
            while(j <= r) {
                temp.push_back(arr[j]);
                j++;
            }
            // write the merged result back into arr[l..r] (temp is offset from 0, arr's range
            // starts at l, hence the l + k index translation)
            for(int k = 0; k < temp.size(); k++) {
                arr[l + k] = temp[k];
            }
        }
};
```

---

## Example

Consider `arr = [5, 1, 4, 2]`, called as `mergeSort(arr, 0, 3)`:

```text
mergeSort(0,3): mid=1
  mergeSort(0,1): mid=0
    mergeSort(0,0): base case
    mergeSort(1,1): base case
    merge(0,0,1): compare arr[0]=5, arr[1]=1 -> temp=[1,5] -> arr becomes [1,5,4,2]
  mergeSort(2,3): mid=2
    mergeSort(2,2): base case
    mergeSort(3,3): base case
    merge(2,2,3): compare arr[2]=4, arr[3]=2 -> temp=[2,4] -> arr becomes [1,5,2,4]
  merge(0,1,3): merge arr[0..1]=[1,5] with arr[2..3]=[2,4]
    i=0(1),j=2(2): 1<=2 -> temp=[1], i=1
    i=1(5),j=2(2): 5<=2? no -> temp=[1,2], j=3
    i=1(5),j=3(4): 5<=4? no -> temp=[1,2,4], j=4 (j>r, loop ends)
    copy remaining left: temp=[1,2,4,5]
  arr becomes [1,2,4,5]
```

Final `arr = [1, 2, 4, 5]`.

---

## Complexity

- **Time:** `O(n log n)` in all cases — the recurrence `T(n) = 2T(n/2) + O(n)` solves to `O(n log n)`.
- **Space:** `O(n)` for the temporary buffers used during merging (a new `temp` per merge call), plus `O(log n)` recursion stack depth.

---

## Pattern to Remember

```text
mergeSort(l, r):
  if l >= r: return
  mid = (l+r)/2
  mergeSort(l, mid); mergeSort(mid+1, r)
  merge(l, mid, r)

merge: two-pointer walk through both sorted halves, always taking the smaller front,
       then append whatever's left of the exhausted side's sibling
```

### Key Idea

> **Merge sort's efficiency comes from doing the "hard part" (merging) on already-sorted inputs — merging two sorted sequences is always linear time, and recursively sorting halves-of-halves-of-halves guarantees every merge operates on already-sorted data, which is what keeps the total work at `O(n log n)` instead of the `O(n^2)` of comparison-based sorts that don't exploit this.**

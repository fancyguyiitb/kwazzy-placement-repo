# Rearrange Array in Alternate Positive and Negative

## Problem

Given an array `arr` of positive and negative integers, rearrange it so that positive and negative numbers alternate, starting with a positive number at index `0`. Relative order within each sign group should be preserved. If the counts of positives and negatives are unequal, the leftover elements (from whichever group is larger) go at the end, in order.

Examples:

```text
arr = [1, 2, 3, -4, -1, 4] → [1, -4, 2, -1, 3, 4]   (4 positives, 2 negatives — 3 and 4 are leftover)
arr = [1, -3, 2, -4]        → [1, -3, 2, -4]         (equal counts, fully alternates)
```

---

## Intuition

Split the array into two separate lists — `pos` (all non-negative values, in original order) and `neg` (all negative values, in original order) — then merge them back into `arr` by alternating: positive at even indices, negative at odd indices. Once one list runs out, whatever's left of the other list (there can be leftovers only if the counts weren't equal) gets appended in order to fill the rest of the array.

---

## Approach

1. Split `arr` into `pos` and `neg` based on sign (`arr[i] >= 0` goes to `pos`, otherwise `neg`), preserving relative order within each.
2. Merge alternately: `k` tracks the current write position in `arr`. While both `pos` and `neg` still have unused elements, write `pos[i]` when `k` is even and `neg[j]` when `k` is odd, advancing the corresponding pointer and `k` each time.
3. **Handle leftovers**: once either `pos` or `neg` is exhausted, the alternating loop stops — but if the two lists had unequal lengths, the longer one still has elements left over. Append whichever list (`pos` or `neg`) still has remaining elements to the rest of `arr`, in order. Without this step, the tail of `arr` would be left holding stale, un-overwritten original values instead of the leftover elements.

---

## Code

```cpp
class Solution {
  public:
    void rearrange(vector<int> &arr) {
        //even indices will have positive numbers and odd indices will have negative numbers
        int n = arr.size();
        vector<int> pos, neg;
        for(int i=0; i<n; i++) {
            if(arr[i] >= 0) {
                pos.push_back(arr[i]);
            }
            else {
                neg.push_back(arr[i]);
            }
        }

        int i=0, j=0, k=0;
        while(i < pos.size() && j < neg.size()) {
            if(k % 2 == 0) {
                arr[k] = pos[i];
                i++;
            }
            else {
                arr[k] = neg[j];
                j++;
            }
            k++;
        }

        // If pos.size() != neg.size(), the loop above stops as soon as the SHORTER of the two runs
        // out, leaving arr[k..n-1] holding stale original values instead of the leftover elements.
        // Append whichever list still has elements remaining, in order, to fill out the rest of arr.
        while(i < pos.size()) {
            arr[k] = pos[i];
            i++;
            k++;
        }
        while(j < neg.size()) {
            arr[k] = neg[j];
            j++;
            k++;
        }
    }
};
```

---

## Example

Consider `arr = [1, 2, 3, -4, -1, 4]` (`pos = [1,2,3,4]`, `neg = [-4,-1]`):

```text
Alternating merge:
k=0 (even): arr[0]=pos[0]=1, i=1, k=1
k=1 (odd):  arr[1]=neg[0]=-4, j=1, k=2
k=2 (even): arr[2]=pos[1]=2, i=2, k=3
k=3 (odd):  arr[3]=neg[1]=-1, j=2, k=4

j(2) == neg.size()(2) -> alternating loop ends

Leftover pos: i=2 < pos.size()=4
  arr[4]=pos[2]=3, i=3, k=5
  arr[5]=pos[3]=4, i=4, k=6
i(4) == pos.size()(4) -> leftover-pos loop ends

Leftover neg: j=2 == neg.size()=2 -> nothing to append
```

Final `arr = [1, -4, 2, -1, 3, 4]`.

---

## Complexity

- **Time:** `O(n)` — one pass to split, one pass to merge (including leftovers).
- **Space:** `O(n)` for the `pos` and `neg` auxiliary lists.

---

## Pattern to Remember

```text
split arr into pos[] and neg[] (preserving order)
merge alternately into arr: pos at even k, neg at odd k, until either list is exhausted
append whatever remains of the OTHER (non-exhausted) list to the end of arr
```

### Key Idea

> **Whenever a "merge two lists" loop stops as soon as either side runs out, always check whether the other side can have leftovers — if the two lists aren't guaranteed equal length, skipping the leftover-append step silently leaves stale, unwritten data in the output instead of an error, making the bug easy to miss without an unequal-length test case.**

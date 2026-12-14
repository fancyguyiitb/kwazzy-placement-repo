# Union of Two Sorted Arrays

## Problem

Given two sorted arrays `arr1` and `arr2` (each may contain duplicates within itself), find their **union** — a sorted array of every distinct value that appears in either array.

Examples:

```text
arr1 = [1, 2, 3], arr2 = [2, 3, 4, 5] → [1, 2, 3, 4, 5]
arr1 = [1, 1, 2],  arr2 = [3]        → [1, 2, 3]
```

---

## Intuition

Since both arrays are already sorted, this is a **merge** (like the merge step of merge sort), with a small twist: skip pushing a value that's already the last thing in the result, so duplicates — whether from within one array or across both — collapse into a single copy. Two pointers `i` and `j` walk `arr1` and `arr2` in lockstep, always advancing whichever one points at the smaller (or tied) current value.

---

## Approach

1. `i = 0`, `j = 0` walk `arr1` and `arr2`.
2. **Merge phase** — while both arrays still have elements:
   - If `arr1[i] <= arr2[j]`: this is the next candidate value. Push it to `result` only if it's not equal to `result.back()` (i.e., not a duplicate of the last thing already added) — but **advance `i` unconditionally either way**. Advancing must not depend on whether the push happened, otherwise whenever `arr1[i]` repeats the last pushed value, neither the pointer nor the loop condition changes and the loop never terminates.
   - Otherwise (`arr2[j] < arr1[i]`): same logic, mirrored for `arr2[j]` and `j`.
3. **Drain remaining elements**: once one array is exhausted, append whatever's left of the other, again only pushing non-duplicates of `result.back()` — these trailing loops already advance their pointer unconditionally (outside the duplicate check), so they don't have the same bug.
4. Return `result`.

---

## Code

```cpp
class Solution {
public:
    vector<int> unionOfTwoSortedArrays(vector<int> &arr1, vector<int> &arr2) {
        vector<int> result;
        int i = 0, j= 0, n = arr1.size(), m = arr2.size();

        while(i < n && j < m) {
            if(arr1[i] <= arr2[j]) {
                // i must advance regardless of whether arr1[i] was a duplicate we chose not to push
                // — otherwise, whenever arr1[i] equals result.back(), i (and the loop condition)
                // never changes and this becomes an infinite loop.
                if(result.empty() || result.back() != arr1[i]) {
                    result.push_back(arr1[i]);
                }
                i++;
            }
            else {
                // same reasoning as above, mirrored for j
                if(result.empty() || result.back() != arr2[j]) {
                    result.push_back(arr2[j]);
                }
                j++;
            }
        }

        //add remaining elements from arr1
        while(i < n) {
            if(result.empty() || result.back() != arr1[i]) {
                result.push_back(arr1[i]);
            }
            i++;
        }
        //add remaining elements from arr2
        while(j < m) {
            if(result.empty() || result.back() != arr2[j]) {
                result.push_back(arr2[j]);
            }
            j++;
        }

        return result;
    }
};
```

---

## Example

Consider `arr1 = [1, 1, 2]`, `arr2 = [3]`:

```text
i=0,j=0: arr1[0]=1 <= arr2[0]=3 -> result empty -> push 1 -> i=1     result=[1]
i=1,j=0: arr1[1]=1 <= arr2[0]=3 -> result.back()=1 == 1 -> skip push -> i=2   result=[1]
i=2,j=0: arr1[2]=2 <= arr2[0]=3 -> result.back()=1 != 2 -> push 2 -> i=3     result=[1,2]

i(3) == n(3) -> merge loop ends

remaining arr1: none (i already at n)
remaining arr2: j=0 < m=1: arr2[0]=3, result.back()=2 != 3 -> push 3 -> j=1   result=[1,2,3]
```

`unionOfTwoSortedArrays` returns **`[1, 2, 3]`**.

---

## Complexity

- **Time:** `O(n + m)` — each pointer advances at most `n` and `m` times respectively.
- **Space:** `O(n + m)` for the output (`O(1)` extra beyond the result itself).

---

## Pattern to Remember

```text
merge two sorted arrays with two pointers, always advancing whichever side produced the current
candidate value; push to result only if it differs from result.back() (dedupe on the fly)

CRITICAL: the pointer advance must be unconditional — never nested inside the "only push if not a
duplicate" check, or the loop can stall forever on a repeated value
```

### Key Idea

> **Merging with de-duplication is still just a merge — the de-dupe check only decides whether to *write* the current value, never whether to *advance past* it. Coupling those two decisions (as duplicated push-and-advance-together code invites) is a classic infinite-loop trap.**

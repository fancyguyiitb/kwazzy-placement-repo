# Intersection of Two Sorted Arrays

## Problem

Given two sorted arrays `arr1` and `arr2`, find their **intersection** — a sorted array of every distinct value that appears in **both**.

Examples:

```text
arr1 = [1, 2, 2, 3], arr2 = [2, 2, 3, 4] → [2, 3]
arr1 = [1, 1, 2, 3],  arr2 = [1, 3, 3]   → [1, 3]
```

---

## Intuition

Since both arrays are sorted, a single **two-pointer sweep** finds every common value without needing a hash set: at each step, compare `arr1[i]` and `arr2[j]`. If they're equal, that's a shared value; if not, whichever pointer is behind (pointing at the smaller value) advances, since that array's current element can't possibly match anything ahead in the other array. Skipping a push for a repeat of `result.back()` de-duplicates the output on the fly.

---

## Approach

1. `i = 0`, `j = 0` walk `arr1` and `arr2`.
2. While both arrays still have elements:
   - **`arr1[i] == arr2[j]`**: a common value found. Push it to `result` only if it's not equal to `result.back()` (de-duplicate) — but **advance both `i` and `j` unconditionally** either way. This is essential: if the advance were nested inside the duplicate check, a repeated shared value would leave both pointers stuck and the loop condition unchanged forever.
   - **`arr1[i] < arr2[j]`**: `arr1[i]` is too small to match anything remaining in `arr2` (since `arr2` is sorted and everything from `j` onward is `>= arr2[j] > arr1[i]`) — advance `i`.
   - **`arr1[i] > arr2[j]`**: symmetric — advance `j`.
3. No need to drain the remaining tail of either array once one is exhausted — only values present in **both** arrays matter, and once either array runs out, no further matches are possible.
4. Return `result`.

---

## Code

```cpp
class Solution {
public:
    vector<int> intersectionOfTwoSortedArrays(vector<int> &arr1, vector<int> &arr2) {
        vector<int> result;
        int i = 0, j= 0, n = arr1.size(), m = arr2.size();

        while(i < n && j < m) {
            if(arr1[i] == arr2[j]) {
                // both i and j must advance regardless of whether this value was a duplicate we
                // chose not to push — otherwise, whenever arr1[i]==arr2[j] equals result.back(),
                // neither pointer moves and the loop condition never changes: infinite loop.
                if(result.empty() || result.back() != arr1[i]) {
                    result.push_back(arr1[i]);
                }
                i++;
                j++;
            }
            else if(arr1[i] < arr2[j]) {
                i++;
            }
            else {
                j++;
            }
        }
        //no need to add remaining elements from arr1 or arr2, as we are only interested in the intersection

        return result;
    }
};
```

---

## Example

Consider `arr1 = [1, 1, 2, 3]`, `arr2 = [1, 3, 3]`:

```text
i=0,j=0: arr1[0]=1 == arr2[0]=1 -> result empty -> push 1 -> i=1, j=1     result=[1]
i=1,j=1: arr1[1]=1, arr2[1]=3 -> 1 < 3 -> i=2
i=2,j=1: arr1[2]=2, arr2[1]=3 -> 2 < 3 -> i=3
i=3,j=1: arr1[3]=3 == arr2[1]=3 -> result.back()=1 != 3 -> push 3 -> i=4, j=2   result=[1,3]

i(4) == n(4) -> loop ends
```

`intersectionOfTwoSortedArrays` returns **`[1, 3]`**.

---

## Complexity

- **Time:** `O(n + m)` — each pointer advances at most `n` and `m` times respectively.
- **Space:** `O(min(n, m))` for the output in the worst case (`O(1)` extra beyond the result itself).

---

## Pattern to Remember

```text
two pointers i, j over sorted arr1, arr2:
  arr1[i] == arr2[j]: push if not a duplicate of result.back(); ALWAYS advance both i and j
  arr1[i] <  arr2[j]: advance i   (arr1[i] too small to match anything left in arr2)
  arr1[i] >  arr2[j]: advance j   (mirror case)

CRITICAL: pointer advancement on a match must be unconditional — never nested inside the
"only push if not a duplicate" check, or the loop can stall forever on a repeated shared value
```

### Key Idea

> **Sortedness turns "find common elements" into a linear sweep instead of a hash-set lookup — whichever pointer is behind can only ever be behind (never catch up to a match by staying put), so it's always safe (and necessary) to advance it, independent of whether a match was just recorded.**

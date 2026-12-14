# Minimise Max Difference Between Heights

## Problem

Given an array `arr` of tower heights and an integer `k`, you may modify **each** tower's height by **either** `+k` or `-k` (exactly once, height can't go negative). Find the **minimum possible difference** between the tallest and shortest tower after making these modifications.

Examples:

```text
arr = [1, 5, 8, 10], k = 2 → 5
```

---

## Intuition

**Sort the array first.** The key insight: the only adjustment direction that can ever *shrink* the spread is raising the **smaller** elements (`+k`) and lowering the **larger** elements (`-k`). Raising an already-large element, or lowering an already-small element, can only push it further from the middle — never helping. So after sorting, the search space collapses to: pick a split point `i`, apply `+k` to everything at indices `0..i` and `-k` to everything at indices `i+1..n-1`, and compute the resulting spread. Try every split point and keep the smallest spread found.

Since the array is sorted, the new minimum and maximum after a given split can be found without recomputing the whole array:
- **New minimum** = `min(arr[0] + k, arr[i+1] - k)` — either the *smallest* raised element, or the *smallest* lowered element (the raised group is still sorted ascending, so its smallest is `arr[0]+k`; same for the lowered group's smallest, `arr[i+1]-k`).
- **New maximum** = `max(arr[i] + k, arr[n-1] - k)` — the *largest* raised element (`arr[i]+k`, since `i` is the last index getting `+k`) vs. the *largest* lowered element (`arr[n-1]-k`).

---

## Approach

1. Sort `arr`. Initialize `ans` to the original spread (`arr[n-1] - arr[0]`) as a baseline.
2. For each split point `i` from `0` to `n-2` (elements `0..i` get `+k`, elements `i+1..n-1` get `-k`):
   - **Validity guard**: if `arr[i+1] - k < 0`, this split is invalid — the smallest element in the "lowered" group would go negative (and since the array is sorted, every element after it in that group would too). Skip this `i`.
   - Compute `minElem` and `maxElem` as described above.
   - Update `ans = min(ans, maxElem - minElem)`.
3. Return `ans`.

---

## Code

```cpp
class Solution {
  public:
    // Only ONE direction of adjustment ever needs considering: raising the smaller elements
    // (+k) and lowering the larger ones (-k) is the only move that can shrink the spread — raising
    // an already-large element or lowering an already-small element can only make the spread worse,
    // so those combinations are correctly never explored here.
    int getMinDiff(vector<int> &arr, int k) {
        //sort the array
        sort(arr.begin(), arr.end());

        //for each index i=1->n-1, we find the maximum and minimum element when we add k to all the elements from 0 to i-1 and subtract k from all the elements from i to n-1.
        int n = arr.size();
        int ans = arr[n - 1] - arr[0]; //initially the difference between max and min element is the answer
        int minElem, maxElem;
        for(int i = 0; i < n - 1; i++) {
            // heights can't go negative: arr[i+1] is the smallest element that would get -k applied
            // (elements i+1..n-1 all get -k), so if even that smallest one goes negative, this whole
            // split point is invalid and every element after it (all >= arr[i+1], since sorted) would
            // be negative too — skip this i entirely
            if(arr[i + 1] - k < 0) 
                continue; //if the next element after subtracting k is negative, we cannot consider this case

            minElem = min(arr[0] + k, arr[i + 1] - k); //minimum element after adding k to all elements from 0 to i-1 and subtracting k from all elements from i to n-1

            // NOTE: this check can never actually trigger — since arr is sorted, arr[n-1] >= arr[i+1],
            // so arr[n-1]-k >= arr[i+1]-k, which the check above already guaranteed is >= 0. Kept
            // here defensively / for clarity, but it's redundant with the first check.
            if(arr[n - 1] - k < 0) 
                continue; //if the last element after subtracting k is negative, we cannot consider this case

            maxElem = max(arr[i] + k, arr[n - 1] - k); //maximum element after adding k to all elements from 0 to i-1 and subtracting k from all elements from i to n-1

            
            ans = min(ans, maxElem - minElem);
        }
        return ans;
    }
};
```

---

## Example

Consider `arr = [1, 5, 8, 10]`, `k = 2`:

```text
sorted: [1, 5, 8, 10], n=4, ans = 10-1 = 9

i=0: split [1|5,8,10] -> +k to [1], -k to [5,8,10]
     arr[1]-k=5-2=3 >= 0, ok
     minElem = min(1+2=3, 5-2=3) = 3
     maxElem = max(1+2=3, 10-2=8) = 8
     ans = min(9, 8-3=5) = 5

i=1: split [1,5|8,10] -> +k to [1,5], -k to [8,10]
     arr[2]-k=8-2=6 >= 0, ok
     minElem = min(1+2=3, 8-2=6) = 3
     maxElem = max(5+2=7, 10-2=8) = 8
     ans = min(5, 8-3=5) = 5

i=2: split [1,5,8|10] -> +k to [1,5,8], -k to [10]
     arr[3]-k=10-2=8 >= 0, ok
     minElem = min(1+2=3, 10-2=8) = 3
     maxElem = max(8+2=10, 10-2=8) = 10
     ans = min(5, 10-3=7) = 5
```

`getMinDiff` returns **5**.

---

## Complexity

- **Time:** `O(n log n)` — dominated by the initial sort; the split-point search is `O(n)`.
- **Space:** `O(1)` extra (in-place sort).

---

## Pattern to Remember

```text
sort(arr)
ans = arr[n-1] - arr[0]
for i in [0, n-2]:
  if arr[i+1] - k < 0: skip (invalid, negative height)
  minElem = min(arr[0]+k, arr[i+1]-k)
  maxElem = max(arr[i]+k, arr[n-1]-k)
  ans = min(ans, maxElem - minElem)
```

### Key Idea

> **When a modification can only help in one specific direction (here: raise the small ones, lower the large ones), sorting first exposes that direction as a single "split point" search — instead of exploring every combination of +k/-k per element, only `n-1` split points ever need checking.**

# Minimum Swaps to Bring Elements Less Than or Equal to K Together

## Problem

Given an array `arr` and an integer `k`, find the **minimum number of swaps** needed to bring all elements that are `<= k` together (into one contiguous block, anywhere in the array).

Examples:

```text
arr = [2, 1, 5, 6, 3], k = 3 → 1
```

---

## Intuition

If there are `count` elements `<= k` in total, then in the final arrangement they must occupy some contiguous block of exactly `count` positions. So the problem becomes: **find a window of size `count`** in the array that already contains the **most** `<= k` elements — that window requires the fewest changes to become "all `<= k`." Any element `> k` currently sitting inside that window must be swapped out for one of the `<= k` elements currently sitting outside it, one swap per such pair — so the number of swaps needed for a given window is exactly the count of `> k` elements inside it.

---

## Approach

1. **Count** the total number of elements `<= k` across the whole array — call it `count`. This fixes the required window size.
2. **Initialize a sliding window** of size `count` at the start of the array (`i = 0` to `count-1`), counting how many of its elements are `<= k` (`currWindow`).
3. `ans = count - currWindow` — the number of `> k` elements in this first window (i.e. swaps needed if this window were chosen).
4. **Slide the window** one position at a time across the rest of the array: for each step, add the element entering from the right (if `<= k`, increment `currWindow`) and remove the element leaving from the left (if `<= k`, decrement `currWindow`) — this maintains `currWindow` incrementally in `O(1)` per step instead of rescanning the whole window.
5. After each slide, update `ans = min(ans, count - currWindow)`.
6. Return `ans` — the minimum swaps needed over all possible windows of size `count`.

---

## Code

```cpp
class Solution {
  public:
    int minSwap(vector<int>& arr, int k) {
        //count the number of elements which are less than or equal to k
        // this also fixes the required WINDOW SIZE: if there are `count` such elements total, the
        // final grouped-together block must span exactly `count` positions somewhere in the array
        int count = 0;
        for(int i=0; i<arr.size(); i++){
            if(arr[i] <= k){
                count++;
            }
        }

        //slide a window of size count and find the number of elements which are greater than k in that window, those are the elements which need to be swapped
        // (each element >k currently inside the window can be swapped with a "<=k" element
        // currently outside it, one swap per pair, so #swaps needed = #(>k elements) in the window)
        int currWindow = 0;

        for(int i=0; i <= count - 1; i++){
            if(arr[i] <= k){
                currWindow++;
            }
        }

        int ans = count - currWindow; // count - currWindow = number of elements >k in this window

        // slide the window one position at a time across the rest of the array, maintaining
        // currWindow incrementally instead of rescanning the whole window each time
        for(int i = count; i < arr.size(); i++) {
            if(arr[i] <= k)
                currWindow++; // new element entering the window from the right

            if(arr[i - count] <= k)
                currWindow--; // old element leaving the window from the left

            ans = min(ans, count - currWindow);
        }

        return ans;
    }
};
```

---

## Example

Consider `arr = [2, 1, 5, 6, 3]`, `k = 3`:

```text
count = number of elements <= 3: 2(yes), 1(yes), 5(no), 6(no), 3(yes) = 3

Initial window [0..2] = [2,1,5]:
  currWindow = 2 (2 and 1 qualify, 5 doesn't)
  ans = count - currWindow = 3 - 2 = 1

Slide to window [1..3] = [1,5,6]:
  entering arr[3]=6: not <=3, currWindow stays 2
  leaving arr[0]=2: <=3, currWindow -- -> 1
  ans = min(1, 3-1=2) = 1

Slide to window [2..4] = [5,6,3]:
  entering arr[4]=3: <=3, currWindow++ -> 2
  leaving arr[1]=1: <=3, currWindow -- -> 1
  ans = min(1, 3-1=2) = 1
```

`minSwap` returns **1** — matching the expected minimum of 1 swap.

---

## Complexity

- **Time:** `O(n)` — one pass to count, one pass to build the first window, one pass to slide across the rest.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
count = number of elements <= k
window size = count
slide a window of that fixed size across arr, tracking how many <=k elements it currently holds
answer = min over all windows of (count - elementsInWindowThatQualify)
```

### Key Idea

> **"Group all qualifying elements together with minimum swaps" always reduces to a fixed-size sliding window problem — the target block's size is fully determined by how many qualifying elements exist, so the only question left is which window of that size already has the fewest elements that need swapping out.**

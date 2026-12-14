# Kth Largest Subarray Sum

## Problem

Given an array `arr` and an integer `k`, consider the sums of **all possible contiguous subarrays**. Find the **`k`th largest** such sum.

Examples:

```text
arr = [1, 2, 3, 4], k = 3

Subarray sums: [1,2,3,4, 3,5,7, 6,10, 10]  (all contiguous subarrays)
Sorted desc:   10,10,7,6,5,4,3,3,2,1
3rd largest → 7
```

---

## Intuition

There are `O(n^2)` subarrays, so `O(n^2)` sums to consider. Sorting all of them is `O(n^2 log n)`.

We only need the `k`th largest, not a full ranking — same situation as [Kth Largest Elements](../Kth%20Largest%20elements%20in%20array/readme.md): keep a **min-heap of size `k`** holding the `k` largest sums seen so far. Its top (the smallest of those `k`) is the answer once every subarray has been considered.

Generating subarray sums efficiently: fix a starting index `i`, then extend the end index `j` from `i` to `n-1`, maintaining a running `sum` — this avoids recomputing each subarray sum from scratch (`O(n^2)` total instead of `O(n^3)`).

---

## Approach

1. Create a min-heap `pq`.
2. For each start index `i` from `0` to `n-1`:
   - Reset `sum = 0`.
   - For each end index `j` from `i` to `n-1`:
     - Add `arr[j]` to the running `sum` (this is the sum of subarray `arr[i..j]`).
     - If the heap has fewer than `k` elements, push `sum`.
     - Else, if `sum` beats the current smallest of the top-k (`pq.top()`), pop it and push `sum` instead.
3. After all subarrays are processed, `pq.top()` — the smallest among the `k` largest sums — is the answer.

---

## Code

```cpp
class Solution {
  public:
    int kthLargest(vector<int> &arr, int k) {
        // Min-heap of size k
        // Stores the k largest subarray sums seen so far
        priority_queue<int, vector<int>, greater<int>> pq;

        int n = arr.size();

        // Generate every subarray
        for(int i = 0; i < n; i++) {
            int sum = 0;

            for(int j = i; j < n; j++) {
                sum += arr[j];

                // Add first k sums
                if(pq.size() < k) {
                    pq.push(sum);
                }
                else if(sum > pq.top()) {
                    // Replace the smallest among our k largest sums
                    pq.pop();
                    pq.push(sum);
                }
            }
        }

        // Smallest among the k largest = kth largest
        return pq.top();
    }
};
```

---

## Example

Consider `arr = [1, 2, 3], k = 2`:

```text
i=0: sum=1 (subarray [1])   → pq size<2 → push 1     → pq={1}
     sum=3 (subarray [1,2]) → pq size<2 → push 3     → pq={1,3}
     sum=6 (subarray [1,2,3]) → size==2, 6>top(1) → pop 1, push 6 → pq={3,6}

i=1: sum=2 (subarray [2])   → size==2, 2>top(3)? no → skip
     sum=5 (subarray [2,3]) → size==2, 5>top(3) → pop 3, push 5 → pq={5,6}

i=2: sum=3 (subarray [3])   → size==2, 3>top(5)? no → skip
```

`pq.top()` = **5** → the 2nd largest subarray sum (sums desc: 6, 5, 3, 3, 2, 1).

---

## Complexity

- **Time:** `O(n^2 log k)` — `O(n^2)` subarray sums generated, each doing at most `O(log k)` heap work.
- **Space:** `O(k)` — the heap holds at most `k` sums at a time.

---

## Pattern to Remember

```text
for every subarray sum (generated via running sum, O(n^2) total):
    heap size < k → push
    else, sum > heap top → pop top, push sum

heap top at the end == kth largest sum
```

### Key Idea

> **Same size-capped min-heap trick as "Kth largest element", applied over subarray sums instead of raw array values — O(n^2 log k) instead of sorting all O(n^2) sums.**

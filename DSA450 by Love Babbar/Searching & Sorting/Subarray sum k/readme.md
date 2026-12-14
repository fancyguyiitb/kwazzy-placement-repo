# Count Subarrays With Sum Zero

## Problem

Given an array `arr`, count the number of (contiguous) subarrays whose elements sum to exactly `0`. Works for arrays that may contain negative numbers.

Examples:

```text
arr = [1, -1, 1, -1] → 4   ([1,-1] at (0,1), [-1,1] at (1,2), [1,-1] at (2,3), whole array (0,3))
```

This solves the general "count subarrays with sum `k`" problem for the specific case `k = 0`; see [Find Subarray With Sum K](../../Arrays/Find%20subarray%20with%20sum%20k/readme.md) for the same technique with an arbitrary target.

---

## Intuition

Let `prefixSum[i]` be the sum of `arr[0..i]`. Any subarray `arr[l..r]` sums to `prefixSum[r] - prefixSum[l-1]`. So a subarray ending at `r` sums to exactly `k` whenever some earlier prefix sum equals `prefixSum[r] - k`. A hash map tracks how many times each prefix sum value has occurred so far, turning "is there a matching earlier prefix?" into an `O(1)` lookup at every index.

Seeding `freq[0] = 1` before the loop handles the edge case where a subarray starts at index `0` — there's no real "earlier prefix" to subtract in that case, but the "empty prefix before index 0" conceptually has sum `0`, and it needs to count once.

---

## Approach

1. `freq[0] = 1` (the empty prefix, sum `0`), `prefixSum = 0`, `count = 0`.
2. For each element in `arr`:
   - Add it to the running `prefixSum`.
   - Compute `rem = prefixSum - k` (here `k = 0`, so `rem = prefixSum`) — if any earlier prefix sum equals `rem`, the subarray between that earlier point and here sums to `k`.
   - `count += freq[rem]` — add however many earlier prefixes matched.
   - **Only after** counting, record the current `prefixSum` in `freq`. This ordering matters: it keeps the current index from being matched against itself, while `freq[0] = 1` (seeded before any iteration) still correctly allows a subarray starting right at index `0` to be counted.
3. Return `count`.

---

## Code

```cpp
class Solution {
  public:
    // count subarrays whose sum is exactly 0
    int findSubarray(vector<int> &arr) {
        return findSubarraySumK(arr, 0);
    }

    // Prefix sum + hash map: a subarray sums to k exactly when some earlier prefix sum equals
    // (currentPrefixSum - k). freq[0]=1 seeds the "empty prefix" so a subarray starting at index 0
    // is correctly counted when its own prefix sum equals k.
    int findSubarraySumK(vector<int> &arr, int k) {
        unordered_map<int, int> freq;
        freq[0] = 1; // Initialize the frequency of sum 0 to 1

        int prefixSum = 0, count = 0;
        for(int i = 0; i < arr.size(); i++) {
            prefixSum += arr[i];

            int rem = prefixSum - k; //find the remaining sum needed to reach k

            count += freq[rem]; // Add the frequency of the remaining sum to the count

            // record AFTER counting, not before — this is what keeps the current index from being
            // matched against itself, while still counting every valid earlier prefix
            freq[prefixSum]++; // Increment the frequency of the current prefix sum
        }

        return count; // Return the total count of subarrays with sum k
    }
};
```

---

## Example

Consider `arr = [1, -1, 1, -1]`, `k = 0`:

```text
freq = {0: 1}, prefixSum = 0, count = 0

i=0 (1):  prefixSum=1, rem=1 -> freq[1]=0 -> count=0;  freq[1]++ -> freq={0:1, 1:1}
i=1 (-1): prefixSum=0, rem=0 -> freq[0]=1 -> count=1;  freq[0]++ -> freq={0:2, 1:1}
i=2 (1):  prefixSum=1, rem=1 -> freq[1]=1 -> count=2;  freq[1]++ -> freq={0:2, 1:2}
i=3 (-1): prefixSum=0, rem=0 -> freq[0]=2 -> count=4;  freq[0]++ -> freq={0:3, 1:2}
```

`findSubarray` returns **4** — matching the four zero-sum subarrays enumerated above.

---

## Complexity

- **Time:** `O(n)` — a single pass, with `O(1)` average-case hash map operations.
- **Space:** `O(n)` for the hash map in the worst case.

---

## Pattern to Remember

```text
freq = {0: 1}, prefixSum = 0, count = 0
for x in arr:
  prefixSum += x
  count += freq[prefixSum - k]   // how many earlier prefixes make a valid subarray ending here
  freq[prefixSum]++              // record AFTER counting, not before
```

### Key Idea

> **"Count subarrays with a target sum" is really "count pairs of prefix sums with a target difference" — a hash map turns the search for a matching earlier prefix into an O(1) lookup, and counting `k=0` as a target is just the general technique applied to the simplest possible target value.**

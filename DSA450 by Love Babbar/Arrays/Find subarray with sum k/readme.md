# Count Subarrays With Sum K

## Problem

Given an array `arr` and an integer `k`, count the number of (contiguous) **subarrays** whose elements sum to exactly `k`. Works for arrays that may contain negative numbers.

Examples:

```text
arr = [1, 1, 1], k = 2 → 2   ([1,1] at indices (0,1) and (1,2))
arr = [1, 2, 3], k = 3 → 2   ([1,2] and [3])
```

---

## Intuition

Let `prefixSum[i]` be the sum of `arr[0..i]`. Any subarray `arr[l..r]` sums to `prefixSum[r] - prefixSum[l-1]`. So a subarray ending at `r` sums to exactly `k` whenever some earlier prefix sum equals `prefixSum[r] - k`. Instead of checking every possible `l` for every `r` (`O(n^2)`), a hash map tracks **how many times each prefix sum value has occurred so far** — so for each `r`, the count of valid subarrays ending there is just a single `O(1)` lookup: `mp[prefixSum[r] - k]`.

Seeding `mp[0] = 1` before the loop handles the edge case where the subarray starts at index `0` (i.e. `prefixSum[r]` itself equals `k` — there's no real "earlier prefix" to subtract, but conceptually the "empty prefix before index 0" has sum `0`, and it should count once).

---

## Approach

1. `mp[0] = 1` (the empty prefix, sum `0`, counted once), `prefixSum = 0`, `count = 0`.
2. For each element in `arr`:
   - Add it to the running `prefixSum`.
   - Compute `remainingSum = prefixSum - k` — if any earlier prefix sum equals this value, the subarray between that earlier point and the current index sums to `k`.
   - `count += mp[remainingSum]` — add however many earlier prefixes matched (there can be more than one if the same prefix sum value recurred).
   - **Only after** counting, record the current `prefixSum` in `mp` (`mp[prefixSum]++`). This ordering matters: it ensures `count` only ever uses prefix sums from *strictly earlier* indices, correctly excluding a degenerate "empty subarray" match, while `mp[0] = 1` (seeded before any iteration) still correctly allows a subarray starting right at index `0` to be counted.
3. Return `count`.

---

## Code

```cpp
class Solution {
  public:
    int cntSubarrays(vector<int> &arr, int k) {
        //we will use the prefix sum and hash map to store the frequency of prefix sum
        unordered_map<int, int> mp;
        mp[0] = 1; //to handle the case when prefix sum itself is equal to k
        int prefixSum = 0, count = 0;

        for(int i=0; i < arr.size(); i++) {
            prefixSum += arr[i];

            // if some earlier prefix sum equals (prefixSum - k), the subarray between that earlier
            // point and here sums to exactly k
            int remainingSum = prefixSum - k;

            // count subarrays ending at i using prefix sums seen so far (indices < i), BEFORE
            // recording the current prefixSum itself — this is what correctly excludes counting an
            // empty subarray, while mp[0]=1 (seeded before the loop) still lets a subarray starting
            // at index 0 be counted when prefixSum itself equals k
            count += mp[remainingSum];

            mp[prefixSum]++;
        }

        return count;
    }
};
```

---

## Example

Consider `arr = [1, 1, 1]`, `k = 2`:

```text
mp = {0: 1}, prefixSum = 0, count = 0

i=0: prefixSum = 1
     remainingSum = 1 - 2 = -1 -> mp[-1] = 0 -> count stays 0
     mp[1]++  -> mp = {0:1, 1:1}

i=1: prefixSum = 2
     remainingSum = 2 - 2 = 0 -> mp[0] = 1 -> count = 1
     mp[2]++  -> mp = {0:1, 1:1, 2:1}

i=2: prefixSum = 3
     remainingSum = 3 - 2 = 1 -> mp[1] = 1 -> count = 2
     mp[3]++  -> mp = {0:1, 1:1, 2:1, 3:1}
```

`cntSubarrays` returns **2** — the subarrays `arr[0..1]` and `arr[1..2]`, both summing to `2`.

---

## Complexity

- **Time:** `O(n)` — a single pass, with `O(1)` average-case hash map operations.
- **Space:** `O(n)` for the hash map in the worst case (up to `n+1` distinct prefix sums).

---

## Pattern to Remember

```text
mp = {0: 1}, prefixSum = 0, count = 0
for x in arr:
  prefixSum += x
  count += mp[prefixSum - k]   // how many earlier prefixes make a valid subarray ending here
  mp[prefixSum]++              // record AFTER counting, not before
```

### Key Idea

> **"Count subarrays with a target sum" is really "count pairs of prefix sums with a target difference" — a hash map turns the search for a matching earlier prefix into an O(1) lookup, and the ordering of count-then-record is what keeps the current index from ever matching against itself.**

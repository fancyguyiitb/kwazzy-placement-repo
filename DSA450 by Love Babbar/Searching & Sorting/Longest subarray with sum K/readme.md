# Longest Subarray With Sum K

## Problem

Given an array `arr` (which may contain negative numbers) and an integer `k`, find the length of the **longest contiguous subarray** whose elements sum to exactly `k`.

Examples:

```text
arr = [10, 5, 2, 7, 1, 9], k = 15 → 4   (subarray [5,2,7,1], indices 1-4)
```

---

## Intuition

Let `prefix[i]` be the sum of `arr[0..i]`. A subarray `arr[l+1..i]` sums to `k` exactly when `prefix[i] - prefix[l] == k`, i.e. `prefix[l] == prefix[i] - k`. A hash map lets this "is there an earlier prefix sum equal to `prefix[i] - k`?" check run in `O(1)`.

The key detail for maximizing *length* (not just counting): only the **first** index at which each prefix sum value occurs is ever stored. Since we want the longest possible span ending at `i`, the earliest `l` with a matching prefix sum always gives the longest subarray — storing later occurrences of the same prefix sum would only ever produce a shorter (or equal) result, so they're simply never overwritten.

---

## Approach

1. `firstIndex` maps a prefix sum value to the **first** index it was seen at. `prefix = 0`, `maxLength = 0`.
2. For each index `i`:
   - Add `arr[i]` to `prefix`.
   - **Special case**: if `prefix == k`, the subarray from the very start (`0..i`) itself sums to `k` — update `maxLength` with `i + 1`. (This represents `l = -1`, "before the array starts," which isn't representable as a stored map entry, so it's handled separately.)
   - **General case**: if `firstIndex` has an entry for `prefix - k`, a subarray from just after that earlier index to `i` sums to `k` — update `maxLength` with `i - firstIndex[prefix - k]`.
   - **Record**, but only if this exact `prefix` value hasn't been seen before — preserving the *first* occurrence, which is what maximizes future subarray lengths.
3. Return `maxLength`.

---

## Code

```cpp
class Solution {
public:
    // Prefix sum + hash map of FIRST occurrences: a subarray (l, i] sums to k exactly when
    // prefix[i] - prefix[l] == k, i.e. prefix[l] == prefix[i] - k. Storing only the first index a
    // given prefix sum was seen at (not every occurrence) is what maximizes the resulting subarray
    // length — the earliest matching l gives the longest possible span to i.
    int longestSubarray(vector<int>& arr, int k) {

        unordered_map<long long, int> firstIndex;

        long long prefix = 0;
        int maxLength = 0;

        for(int i = 0; i < arr.size(); i++) {

            prefix += arr[i];

            // Subarray from 0 to i (i.e. l = -1, "before the array starts" — not representable as
            // a stored firstIndex entry, so handled as a special case here)
            if(prefix == k)
                maxLength = max(maxLength, i + 1);

            // Need previous prefix = prefix - k
            int remaining = prefix - k;
            if(firstIndex.find(remaining) != firstIndex.end()) {
                maxLength = max(
                    maxLength,
                    i - firstIndex[remaining]
                );
            }

            // Store ONLY the first occurrence
            if(firstIndex.find(prefix) == firstIndex.end()) {
                firstIndex[prefix] = i;
            }
        }

        return maxLength;
    }
};
```

---

## Example

Consider `arr = [10, 5, 2, 7, 1, 9]`, `k = 15`:

```text
firstIndex = {}, prefix = 0, maxLength = 0

i=0 (10): prefix=10. 10==15? no. remaining=-5, not found. store firstIndex[10]=0
i=1 (5):  prefix=15. 15==15 -> maxLength=max(0,2)=2. remaining=0, not found. store firstIndex[15]=1
i=2 (2):  prefix=17. remaining=2, not found. store firstIndex[17]=2
i=3 (7):  prefix=24. remaining=9, not found. store firstIndex[24]=3
i=4 (1):  prefix=25. remaining=10, FOUND at firstIndex[10]=0 -> maxLength=max(2, 4-0=4)=4
          store firstIndex[25]=4
i=5 (9):  prefix=34. remaining=19, not found. store firstIndex[34]=5
```

`longestSubarray` returns **4** — the subarray `[5,2,7,1]` (indices `1` to `4`).

---

## Complexity

- **Time:** `O(n)` — single pass, `O(1)` average hash map operations.
- **Space:** `O(n)` for the hash map in the worst case.

---

## Pattern to Remember

```text
firstIndex = {}, prefix = 0, maxLength = 0
for i, x in enumerate(arr):
  prefix += x
  if prefix == k: maxLength = max(maxLength, i+1)          // subarray from the very start
  if (prefix - k) in firstIndex: maxLength = max(maxLength, i - firstIndex[prefix-k])
  if prefix not in firstIndex: firstIndex[prefix] = i       // only the FIRST occurrence
```

### Key Idea

> **When maximizing length (not counting occurrences), a prefix-sum hash map should store only the first index each sum was seen at — keeping later occurrences would only ever shrink the resulting subarray span, never grow it, since length is measured from that stored index to the current one.**

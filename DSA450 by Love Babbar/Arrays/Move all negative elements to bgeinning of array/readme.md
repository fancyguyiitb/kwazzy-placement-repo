# Move All Negative Elements to Beginning of Array

## Problem

Given an array `arr` of integers, rearrange it **in-place** so that all negative numbers come before all non-negative numbers.

Examples:

```text
arr = [-1, 2, -3, 4, -5, 6] → [-1, -3, -5, 4, 2, 6]
```

---

## Intuition

This is a single-pass **partitioning** problem (same family as the Lomuto partition scheme used in quicksort, and structurally similar to the [Sort 0,1,2 (DNF)](../Sort%200%2C%201%2C%202%20%28DNF%20algo%29/readme.md) problem, just with 2 regions instead of 3). Maintain a boundary `index` marking "everything before this is confirmed negative." Scan left to right: whenever a negative number is found, swap it into that boundary and grow the boundary by one. Positive numbers are simply left where the scan finds them (or get pushed further right later, when a negative is swapped past them).

---

## Approach

1. `index` starts at `0` — the boundary of the "negatives so far" region `[0, index)`.
2. Scan `i` from `0` to `n-1`:
   - If `arr[i] < 0`: swap `arr[i]` with `arr[index]`, then `index++` — this places the negative at the next available front slot and extends the negatives region.
   - If `arr[i] >= 0`: do nothing, just continue the scan.
3. After the scan, everything in `[0, index)` is negative and everything in `[index, n)` is non-negative.

This preserves the **relative order of the negatives** (each negative found is placed at the next front slot, in the order it was encountered), but does **not** preserve the relative order of the positives.

---

## Code

```cpp
class Solution {
    public:
        // Lomuto-style partition: `index` marks the boundary of the finalized "all negatives so far"
        // region [0, index). Every negative found at i is swapped into that boundary and the boundary
        // grows; positives are simply skipped over (left where the scan finds them, or eventually
        // swapped further right by a later negative). This preserves the RELATIVE ORDER of the
        // negatives (each one lands at the next available front slot, in the order encountered), but
        // does NOT preserve the relative order of the positives.
        void moveNegativesToStart(vector<int> &arr) {
            int index = 0; // Initialize index for the next negative number
            for(int i=0; i < arr.size(); i++) {
                if(arr[i] < 0) {
                    swap(arr[i], arr[index]); // Swap the current negative number with the number at the index
                    index++; // Move the index to the next position for the next negative number
                }
            }
        }
};
```

---

## Example

Consider `arr = [-1, 2, -3, 4, -5, 6]`:

```text
index=0
i=0: arr[0]=-1 < 0 -> swap(arr[0],arr[0]) (no-op) -> index=1        arr=[-1,2,-3,4,-5,6]
i=1: arr[1]=2, not negative -> skip
i=2: arr[2]=-3 < 0 -> swap(arr[2],arr[1]) -> index=2                arr=[-1,-3,2,4,-5,6]
i=3: arr[3]=4, not negative -> skip
i=4: arr[4]=-5 < 0 -> swap(arr[4],arr[2]) -> index=3                arr=[-1,-3,-5,4,2,6]
i=5: arr[5]=6, not negative -> skip
```

Final `arr = [-1, -3, -5, 4, 2, 6]` — all negatives (`-1, -3, -5`, in their original relative order) come before all non-negatives (`4, 2, 6`, order not preserved).

---

## Complexity

- **Time:** `O(n)` — single pass, each element examined once.
- **Space:** `O(1)` — partitioned entirely in place.

---

## Pattern to Remember

```text
index = 0
for i in [0, n):
  if arr[i] < 0: swap(arr[i], arr[index]); index++
// [0, index) is all negatives, [index, n) is all non-negatives
```

### Key Idea

> **A single boundary pointer that only ever grows is enough to partition an array into two groups in one pass — swap a "belongs at the front" element into the boundary slot and advance it, and everything else naturally ends up on the other side without needing a second pass or extra storage.**

# Sort Array by Set Bit Count

## Problem

Given an array `arr`, sort it in **decreasing order of the number of set bits** (`1`s in binary representation) of each element. If two elements have the same set-bit count, preserve their **original relative order**.

Examples:

```text
arr = [5, 2, 3, 9, 4, 6, 7, 15, 32] → [15, 7, 5, 3, 9, 6, 2, 4, 32]
```

---

## Intuition

This is a direct application of a **custom comparator sort**: define "greater" as "more set bits," and sort by that instead of numeric value. The one subtlety is the tie-breaking rule — "preserve original relative order for ties" is exactly what a **stable sort** guarantees, and a plain (unstable) `sort` explicitly does *not* guarantee this for equal-comparing elements.

---

## Approach

1. Use `stable_sort` (not `sort`) with a custom comparator.
2. The comparator: `__builtin_popcount(a) > __builtin_popcount(b)` — this orders elements by **descending** set-bit count (`__builtin_popcount` is a compiler builtin that counts the number of `1` bits in an integer's binary representation).
3. Because `stable_sort` is used, any two elements with equal set-bit counts retain their original relative order from the input array — a requirement the comparator alone can't enforce, since it treats equal-count elements as "neither less than the other" without saying anything about their relative placement.

---

## Code

```cpp
class Solution {
public:
    // stable_sort (not plain sort) is required here: when two numbers have the same set-bit count,
    // their relative order from the original array must be preserved — a plain sort makes no such
    // guarantee for equal-comparing elements, while stable_sort explicitly does.
    vector<int> sortBySetBitCount(vector<int>& arr) {

        stable_sort(arr.begin(), arr.end(), [](int a, int b) {
            return __builtin_popcount(a) > __builtin_popcount(b); // descending by number of set bits
        });

        return arr;
    }
};
```

---

## Example

Consider `arr = [5, 2, 3, 9, 4, 6, 7, 15, 32]`:

```text
value:  5    2    3    9    4    6    7    15   32
binary: 101  10   11   1001 100  110  111  1111 100000
bits:   2    1    2    2    1    2    3    4    1

Group by descending bit count, preserving original relative order within each group:
  4 bits: [15]
  3 bits: [7]
  2 bits: [5, 3, 9, 6]   (original order: 5 at idx0, 3 at idx2, 9 at idx3, 6 at idx4)
  1 bit:  [2, 4, 32]     (original order: 2 at idx1, 4 at idx5, 32 at idx8)
```

`sortBySetBitCount` returns **`[15, 7, 5, 3, 9, 6, 2, 4, 32]`**.

---

## Complexity

- **Time:** `O(n log n · B)` where `B` is the cost of `__builtin_popcount` (effectively `O(1)`, a single hardware instruction on most platforms) — dominated by the sort itself.
- **Space:** `O(n)` — `stable_sort` typically needs auxiliary space proportional to the input size (unlike `sort`, which can usually sort in-place).

---

## Pattern to Remember

```text
stable_sort(arr, comparator = "more set bits comes first")
```

### Key Idea

> **Whenever a sort's tie-breaking rule is "preserve original order," reach for a stable sort instead of trying to encode that into the comparator — a comparator can express "how to order unequal elements," but "what to do when they're equal" is exactly what stability, not the comparator, is responsible for.**

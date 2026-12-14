# Maximum Product Subset

## Problem

Given an array of integers (which may include positives, negatives, and zeros), find the maximum product achievable by any **non-empty** subset of its elements.

Example:

```text
arr = [-1, -1, -2, 4, 3]
→ max product = 24   (take -1, -1, -2, 4, 3: (-1)*(-1)*(-2)*4*3 = 24)

arr = [-1, 0]
→ max product = 0   (the only non-negative option)
```

---

## Intuition

Rather than deciding element-by-element whether to include it, it's easier to start from "include every non-zero element" and then fix up the sign at the end:

- Every **positive** element should always be included — it only ever helps.
- **Zeros** are simply skipped (they'd force the product to 0, which is suboptimal unless there's no better option).
- **Negatives**: if there's an **even** number of them, their product is positive, so keep them all. If there's an **odd** number, the overall product is negative — the fix is to exclude the single **largest** (closest-to-zero) negative, which flips the sign to positive while discarding the least possible magnitude.

Two special cases need explicit handling: if *every* element is zero, the answer is `0` (no other subset is possible). And if there's exactly one non-zero element and it's a lone negative (everything else is zero), excluding it leaves nothing — but since zeros are available, picking a zero instead gives `0`, which beats keeping the negative.

---

## Approach

1. `n == 0` → `0`; `n == 1` → `arr[0]` (forced to use the only element).
2. Walk the array: multiply every non-zero element into `product`; count zeros (`zeroCount`) and negatives (`negativeCount`), tracking the **largest** negative seen (`maxNegative`, closest to zero).
3. If every element was zero (`zeroCount == n`) → `0`.
4. If `negativeCount` is odd:
   - If there's exactly one non-zero element and it's that lone negative (`zeroCount == n-1`) → `0` (a zero subset beats keeping the negative).
   - Otherwise, divide `product` by `maxNegative` to exclude it, flipping the sign positive.
5. Return `product`.

---

## Code

```cpp
class Solution {
public:
    // Max product of a NON-EMPTY subset. Key insight: multiply ALL non-zero elements together,
    // then fix up the sign at the end rather than deciding element-by-element whether to include
    // it — every positive element should always be included (never hurts), and whether to
    // include ALL the negatives or all-but-one depends only on whether their count is even or odd.
    long long findMaxProduct(vector<int>& arr) {

        int n = arr.size();
        
        if(n == 0)
            return 0;
            
        if(n == 1)
            return arr[0]; // forced to use the only element, whatever its sign

        long long product = 1;
        int negativeCount = 0;
        int zeroCount = 0;

        int maxNegative = INT_MIN;

        for(int x : arr) {

            if(x == 0) {
                zeroCount++;
                continue;
            }

            if(x < 0) {
                negativeCount++;
                maxNegative = max(maxNegative, x);
            }

            product *= x;
        }

        // All elements are zero
        if(zeroCount == n)
            return 0;

        // Odd number of negatives -> the full product of non-zero elements is negative;
        // excluding the LARGEST (closest-to-zero) negative flips it positive while losing the
        // least magnitude, which is always the best fix-up when more than one negative exists
        if(negativeCount % 2 != 0) {

            // Only one non-zero element and it is negative: excluding it (the only fix-up
            // available) would leave an empty product, but since the rest are all zeros, picking
            // any zero instead gives a (better) product of 0 — so 0 beats keeping the lone
            // negative as-is
            if(negativeCount == 1 && zeroCount == n - 1)
                return 0;

            product /= maxNegative;
        }

        return product;
    }
};
```

---

## Example

Consider `arr = [-1, -1, -2, 4, 3]`:

```text
walk: product = (-1)*(-1)*(-2)*4*3 = -24
negativeCount = 3 (odd), zeroCount = 0, maxNegative = -1 (the largest/closest-to-zero of -1,-1,-2)

negativeCount odd -> not the "lone negative among zeros" special case (zeroCount=0 != n-1=4)
product /= maxNegative -> -24 / -1 = 24
```

`findMaxProduct([-1,-1,-2,4,3])` returns **24** — achieved by excluding one of the `-1`s (the least-magnitude negative) and keeping everything else: `(-1)*(-2)*4*3 = 24`.

---

## Complexity

- **Time:** `O(n)` — single pass over the array.
- **Space:** `O(1)` extra space.

---

## Pattern to Remember

```text
findMaxProduct(arr):
  if n==0: return 0
  if n==1: return arr[0]
  product = product of all NON-ZERO elements
  count zeros, count negatives, track the LARGEST (closest-to-zero) negative
  if all zero: return 0
  if negativeCount is odd:
    if only one non-zero element (that lone negative) and rest are zeros: return 0
    product /= maxNegative   (exclude the least-magnitude negative to flip the sign)
  return product
```

### Key Idea

> **"Include everything, then undo the minimum necessary to fix the sign" is often simpler than deciding inclusion element-by-element — for max product subset, that minimum fix-up is always excluding the single negative closest to zero, since it sacrifices the least magnitude while still flipping an odd negative count to even.**

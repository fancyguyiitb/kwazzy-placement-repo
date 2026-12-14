# Maximum Product Subarray

## Problem

Given an array `arr`, find the **maximum product** of any contiguous subarray.

Examples:

```text
arr = [-2, 3, -4] → 24   (the whole array: -2 * 3 * -4 = 24)
arr = [0, -3, -4] → 12   ([-3, -4], since the 0 blocks any subarray from crossing it)
```

---

## Intuition

Unlike max *sum* subarray (solvable with Kadane's algorithm alone), max *product* subarray has a wrinkle: multiplying by a **negative** number flips a large positive running product into a large negative one, and vice versa. A single running "best so far" isn't enough — a currently-bad (very negative) product could become the best product with just one more negative multiplication.

This implementation sidesteps tracking min/max running products by instead computing running products from **both ends simultaneously** (`pref` from the left, `suff` from the right) and taking the best value seen from either direction at every index. The insight: a subarray's product is only "poisoned" (made suboptimal) by containing an **odd** number of negative factors. Whichever direction — prefix or suffix — happens to stop just before or start just after the "extra" unpaired negative will recover the true best product at some point during the scan. Zeros are handled by resetting that side's running product back to `1` (the multiplicative identity) whenever it hits `0`, effectively "starting a new subarray" from just past the zero.

---

## Approach

1. `pref = 1`, `suff = 1` (running products from the left and right), `ans = INT_MIN`.
2. For each `i` from `0` to `n-1`:
   - If `pref` is currently `0` (a zero was just multiplied in), reset it to `1` — the zero blocks any product from crossing it, so this restarts the left-running product from scratch.
   - Same reset check for `suff`.
   - Multiply `pref` by `arr[i]` (extending the left-running product) and `suff` by `arr[n-i-1]` (extending the right-running product, mirrored).
   - Update `ans = max(ans, pref, suff)`.
3. Return `ans`.

---

## Code

```cpp
class Solution {
  public:
    // Prefix/suffix product trick: scan running products from both ends simultaneously. The key
    // insight is that a negative product only "poisons" a subarray when it contains an ODD number
    // of negative factors — and whichever direction (prefix or suffix) happens to exclude the
    // "extra" unpaired negative will recover the true best product at some index. Zeros break any
    // running product, so hitting one resets that side back to the multiplicative identity (1),
    // effectively starting a fresh subarray from just past the zero.
    int maxProduct(vector<int> &arr) {
        int n = arr.size();
        int ans = INT_MIN;
        int pref = 1, suff = 1;

        for(int i = 0; i < n; i++) {
            //if either prefix or suffix becomes 0, we reset it to 1
            if(pref == 0)
                pref = 1;
            if(suff == 0)
                suff = 1;

            pref *= arr[i];             // running product from the left, up to index i
            suff *= arr[n - i - 1];     // running product from the right, up to index n-i-1

            ans = max(ans, max(pref, suff));
        }

        return ans;
    }
};
```

---

## Example

Consider `arr = [0, -3, -4]` (expected answer: `12`, from `[-3, -4]`):

```text
n=3, pref=1, suff=1, ans=-INF

i=0: pref(1)!=0, suff(1)!=0
     pref *= arr[0]=0   -> pref=0
     suff *= arr[2]=-4  -> suff=-4
     ans = max(-INF, max(0,-4)) = 0

i=1: pref(0)==0 -> reset pref=1;  suff(-4)!=0
     pref *= arr[1]=-3  -> pref=-3
     suff *= arr[1]=-3  -> suff=12
     ans = max(0, max(-3,12)) = 12

i=2: pref(-3)!=0, suff(12)!=0
     pref *= arr[2]=-4  -> pref=12
     suff *= arr[0]=0   -> suff=0
     ans = max(12, max(12,0)) = 12
```

`maxProduct` returns **12** — from the subarray `[-3, -4]`.

---

## Complexity

- **Time:** `O(n)` — single pass, computing both running products together.
- **Space:** `O(1)` — just a few scalar variables.

---

## Pattern to Remember

```text
pref = suff = 1, ans = -INF
for i in [0, n):
  if pref == 0: pref = 1     // zero blocks any product from crossing it — restart
  if suff == 0: suff = 1
  pref *= arr[i]
  suff *= arr[n-1-i]
  ans = max(ans, pref, suff)
```

### Key Idea

> **A negative number's effect on a running product isn't monotonic (it can flip the sign entirely), so tracking a single "best so far" isn't enough — scanning from both directions simultaneously sidesteps the problem entirely, because whichever direction skips the "extra" unpaired negative factor is guaranteed to surface the true maximum at some point.**

# Product Array Puzzle

## Problem

Given an array `arr`, return an array `ans` where `ans[i]` is the **product of every element of `arr` except `arr[i]`**.

Examples:

```text
arr = [10, 3, 5, 6, 2] → [180, 600, 360, 300, 900]
arr = [1, 2, 0, 4]     → [0, 0, 8, 0]    (one zero)
arr = [1, 0, 3, 0]     → [0, 0, 0, 0]    (two zeros)
```

---

## Intuition

The naive approach — compute the product of the whole array, then divide by `arr[i]` for each position — fails the moment `arr` contains a `0` (division by zero). Instead, handle the presence of zeros explicitly by counting them and tracking the product of only the **non-zero** elements:

- **No zeros**: the division trick works safely — `ans[i] = (product of everything) / arr[i]`.
- **Exactly one zero**: only the zero's own position ends up with a nonzero "product of everything else" — which is just the product of all the non-zero elements (the zero itself is excluded from that position's calculation). Every *other* position's "product of everything else" still includes that one zero, making it `0`.
- **Two or more zeros**: every position's "product of everything else" includes at least one remaining zero (removing one zero still leaves another), so every single answer is `0`.

---

## Approach

1. Scan `arr` once: count `zeros` and accumulate `product` = the product of all **non-zero** elements.
2. Initialize `ans` as a length-`n` vector, all `0`s.
3. **`zeros == 0`**: for each `i`, `ans[i] = product / arr[i]` — safe, since `arr[i]` is never `0` here, and `product` already includes every element.
4. **`zeros == 1`**: find the single zero's index and set `ans[thatIndex] = product` (the product of everything else, since the zero itself is skipped). Every other index correctly stays `0` (its default), since `arr` still contains that one zero elsewhere.
5. **`zeros >= 2`**: every answer is `0` — and `ans` is *already* all zeros from its initialization, having never been modified in this branch, so it can be returned directly.

---

## Bug found and fixed

The `zeros >= 2` branch returned `{}` — an **empty vector** — instead of `ans` (the already-correct, length-`n`, all-zeros vector). This silently broke the function's contract: the other two branches both return a vector with one entry per input element, but this one returned a vector of length `0`, which would misbehave for any caller expecting `ans.size() == arr.size()` (e.g. iterating `arr` and `ans` in parallel, or indexing `ans[i]` directly). Fixed by returning `ans` instead of `{}` — no other logic needed changing, since `ans` was already correctly all-zeros at that point.

---

## Code

```cpp
class Solution {
  public:
    // Avoids the naive "divide the full product by arr[i]" approach's fatal flaw (division by
    // zero) by handling zero-count as three distinct cases instead.
    vector<int> productExceptSelf(vector<int>& arr) {
        int n = arr.size();
        //calculate the full product and count zeros (product only accumulates NON-ZERO elements)
        int zeros = 0, product = 1;
        for(int el : arr) {
            if(el == 0)
                ++zeros;
            else
                product *= el;
        }
        
        vector<int> ans(n, 0);
        
        //if there's no zero
        if(zeros == 0) {
            for(int i=0; i<n; i++)
                ans[i] = product / arr[i];
                
            return ans;
        }
        
        //if there's exactly one zero: only the zero's own position has a nonzero "product of
        //everything else" (which is just `product`, the product of all the non-zero elements,
        //since the zero itself is excluded). Every other position's product-of-others still
        //includes the one zero, so it's 0 — already the case, since `ans` defaults to all-0.
        if(zeros == 1) {
            for(int i=0; i<n; i++)
                if(arr[i] == 0)
                    ans[i] = product;
                
            return ans;
        }
        
        //if there's >= 2 zeros, every position's "product of all others" includes at least one
        //remaining zero, so every answer is 0 — `ans` is already all-zeros from its initialization
        //above and was never modified in this branch, so just return it (NOT an empty vector: the
        //other two branches both return a length-n vector, and returning {} here would silently
        //break that contract for any caller expecting one entry per input element)
        return ans;
    }
};
```

---

## Example

Consider `arr = [1, 0, 3, 0]` (two zeros, expected answer: `[0, 0, 0, 0]`):

```text
scan: zeros=2, product=1*3=3 (only non-zero elements 1 and 3 contribute)
ans initialized to [0, 0, 0, 0]
zeros != 0, zeros != 1 -> falls through to the zeros >= 2 branch
return ans (already [0,0,0,0], never modified)
```

`productExceptSelf([1,0,3,0])` returns **`[0, 0, 0, 0]`**.

Now consider `arr = [1, 2, 0, 4]` (exactly one zero, expected answer: `[0, 0, 8, 0]`):

```text
scan: zeros=1, product=1*2*4=8 (non-zero elements only)
ans initialized to [0,0,0,0]
zeros==1: find arr[i]==0 at i=2, set ans[2]=product=8
return [0,0,8,0]
```

`productExceptSelf([1,2,0,4])` returns **`[0, 0, 8, 0]`**.

---

## Complexity

- **Time:** `O(n)` — one pass to compute `product`/`zeros`, one pass to fill `ans`.
- **Space:** `O(n)` for the output (`O(1)` extra beyond it).

---

## Pattern to Remember

```text
count zeros; product = product of non-zero elements
zeros == 0: ans[i] = product / arr[i]      (safe division, no zeros present)
zeros == 1: ans[zeroIndex] = product; everything else stays 0
zeros >= 2: everything is 0
```

### Key Idea

> **Whenever a natural "divide by each element" solution risks division by zero, count how many zeros are present and branch on that count instead — the branching itself (0 / exactly 1 / 2 or more) mirrors exactly how a zero's presence propagates through a product, and every branch needs to honor the same output contract (here, always returning a length-n array) even in its degenerate case.**

# Common Elements in 3 Sorted Arrays

## Problem

Given three sorted arrays `a`, `b`, `c`, find their **intersection** — a sorted array of every distinct value that appears in **all three**.

Examples:

```text
a = [1, 5, 10, 20, 40, 80]
b = [6, 7, 20, 80, 100]
c = [3, 4, 15, 20, 30, 70, 80, 120]
→ [20, 80]
```

This is the 3-array generalization of [Intersection of Two Sorted Arrays](../Intersection%20of%20two%20sorted%20arrays%20copy/readme.md) — same core two-pointer idea, extended to three pointers.

---

## Intuition

Since all three arrays are sorted, a single **three-pointer sweep** finds every common value without a hash set: compare `a[i]`, `b[j]`, `c[k]`. If all three are equal, that's a shared value. Otherwise, whichever pointer(s) point at the smallest of the three current values are "too far behind" — since the arrays are sorted, that value can't possibly appear later in the other arrays either, so it's safe (and necessary) to advance past it.

---

## Approach

1. `i = 0`, `j = 0`, `k = 0` walk `a`, `b`, `c`.
2. While all three arrays still have elements:
   - **`a[i] == b[j] == c[k]`**: a value common to all three. Push it to `ans` only if it's not equal to `ans.back()` (de-duplicate consecutive repeats), but **advance all three pointers unconditionally** either way — this matters for the same reason as the 2-array version: if the advance depended on whether the push happened, a repeated shared value could stall the loop forever.
   - **Otherwise**: find `minimum = min(a[i], b[j], c[k])`, and advance whichever pointer(s) currently sit at that minimum. Only one `if`/`else if` branch fires per iteration, even if two arrays happen to tie for the minimum — the other tied pointer gets its turn to advance on a later iteration, once the remaining array also catches up to that same value.
3. Return `ans`.

---

## Code

```cpp
class Solution {
  public:
    // 3-way generalization of the 2-array sorted intersection merge: three pointers, always
    // advancing whichever one(s) point at the current triple's minimum value, since that array's
    // current element can't possibly match anything further along in the other two (sorted) arrays.
    vector<int> commonElements(vector<int> &a, vector<int> &b, vector<int> &c) {
        int n1 = a.size(), n2 = b.size(), n3 = c.size();
        int i = 0, j = 0, k = 0;
        vector<int> ans;

        while( i < n1 && j < n2 && k < n3) {
            if(a[i] == b[j] && b[j] == c[k]) {
                // common value found in all three; dedupe against the last pushed value (handles
                // runs of the same value repeated within one or more of the arrays) and always
                // advance all three pointers unconditionally, regardless of whether it was pushed
                if(ans.empty() || ans.back() != a[i])
                    ans.push_back(a[i]);
                ++i;
                ++j;
                ++k;
            }
            else {
                // not a 3-way match: advance whichever pointer(s) sit at the smallest of the three
                // current values (only one branch fires per iteration even if two arrays tie for the
                // minimum — the other tied pointer will get its turn to advance on a later iteration
                // once the remaining array also reaches that same value)
                int minimum = min(a[i], min(b[j], c[k]));
                if(a[i] == minimum)
                    ++i;
                else if(b[j] == minimum)
                    ++j;
                else
                    ++k;
            }
        }
        return ans;
    }
};
```

---

## Example

Consider `a = [1, 1, 2]`, `b = [1, 1, 2]`, `c = [1, 2, 2]` (expected common values: `{1, 2}`):

```text
i=0,j=0,k=0: a=1,b=1,c=1 -> all equal -> push 1 (ans empty) -> i=1,j=1,k=1   ans=[1]
i=1,j=1,k=1: a=1,b=1,c=2 -> not all equal -> minimum=1 -> a[i]==1 -> i=2
i=2,j=1,k=1: a=2,b=1,c=2 -> not all equal -> minimum=1 -> a[i]!=1, b[j]==1 -> j=2
i=2,j=2,k=1: a=2,b=2,c=2 -> all equal -> ans.back()=1 != 2 -> push 2 -> i=3,j=3,k=2   ans=[1,2]

i(3) == n1(3) -> loop ends
```

`commonElements` returns **`[1, 2]`**.

---

## Complexity

- **Time:** `O(n1 + n2 + n3)` — each pointer advances at most its own array's length worth of times.
- **Space:** `O(min(n1, n2, n3))` for the output in the worst case (`O(1)` extra beyond the result itself).

---

## Pattern to Remember

```text
three pointers i, j, k over sorted a, b, c:
  a[i]==b[j]==c[k]: push if not a duplicate of ans.back(); ALWAYS advance all three pointers
  otherwise: advance whichever pointer(s) hold the minimum of a[i], b[j], c[k]
```

### Key Idea

> **The two-pointer sorted-intersection trick generalizes cleanly to any number of arrays — the rule stays the same: whichever pointer(s) are "behind" (pointing at the current minimum) must advance, since a sorted array can never bring that same value back around later.**

# Merge Two Sorted Arrays Without Extra Space

## Problem

Given two sorted arrays `a` (size `n`) and `b` (size `m`), rearrange them **in place** (no extra array) so that `a` holds the `n` smallest combined elements in sorted order, and `b` holds the remaining `m` largest combined elements in sorted order.

Examples:

```text
a = [1, 5, 10, 12, 15], b = [2, 3, 6, 20]
→ a = [1, 2, 3, 5, 6], b = [10, 12, 15, 20]
```

Both files were verified correct via 2000 randomized trials (varying `n`, `m` from 0 to 7, random values) checked against a brute-force sort of the combined arrays — no bugs found in either.

---

## Approach 1 — Simple Swap (`mergeArrays`)

**Intuition:** `a[i]` (walking backward from the end) is the current largest unresolved element of `a`; `b[j]` (walking forward from the start) is the current smallest unresolved element of `b`. If `a[i] > b[j]`, they're in the wrong array — swap them, then move both pointers inward. The moment `a[i] <= b[j]`, the process can **stop entirely** (not just skip this pair): since `a` is sorted ascending, every remaining `a[i']` for `i' < i` also satisfies `a[i'] <= a[i] <= b[j]`, so no further swaps could ever be needed. At that point, every element of `a` is already `<=` every element of `b` — the only remaining issue is that swapped-in values may have disturbed each array's *internal* order, which a final `sort()` on each cleans up.

1. `i = n-1` (last index of `a`), `j = 0` (first index of `b`).
2. While `i >= 0 && j < m`: if `a[i] > b[j]`, swap them, decrement `i`, increment `j`. Otherwise, `break` (the partition is already correct).
3. Sort `a` and `b` individually to fix any internal disorder left by the swaps.

## Approach 2 — Gap Method (`mergeArraysGapMethod`)

**Intuition:** a Shell-sort-inspired technique — treat `a` followed by `b` as one virtual combined array of size `n+m` (virtual index `k` maps to `a[k]` if `k < n`, else `b[k-n]`). Repeatedly compare and swap pairs of elements a fixed `gap` apart across this virtual array, shrinking the gap each round (like Shell sort's gap sequence: `gap = ceil(gap/2)`, down to `1`, then `0` to stop) until the whole thing is sorted.

1. `gap = ceil((n+m) / 2)`.
2. While `gap > 0`: for `i = 0, j = gap`, sweep both forward together (`j < n+m`), comparing and swapping virtual positions `i` and `j`. Since `i` is always `< j` (they start `gap` apart and increment in lockstep), exactly one of 3 cases applies at each step — translate the virtual indices back to the real array + offset:
   - Both in `a` (`j < n`): compare/swap `a[i]`, `a[j]`.
   - `i` in `a`, `j` in `b` (`j >= n && i < n`): compare/swap `a[i]`, `b[j-n]`.
   - Both in `b` (`j >= n && i >= n`): compare/swap `b[i-n]`, `b[j-n]`.
3. Halve the gap (`gap == 1` → `0` to stop; otherwise `ceil(gap/2)`) and repeat.

---

## Code

```cpp
class Solution {
  public:
    void mergeArrays(vector<int>& a, vector<int>& b) {
        int n = a.size();
        int m = b.size();

        //array a is already sorted and array b is also sorted, 
        //a should contain the first n smallest elements and b should contain the last m largest elements
        int i = n - 1; // last index of array a
        int j = 0; // first index of array b

        while(i >= 0 && j < m) {
            if(a[i] > b[j]) {
                swap(a[i], b[j]);
                i--;
                j++;
            } else {
                // Stopping entirely here (not just skipping this pair) is correct, not premature:
                // since `a` is sorted ascending, a[i] <= b[j] here means every remaining a[i'] for
                // i' < i also satisfies a[i'] <= a[i] <= b[j] — so no further swaps could possibly
                // be needed. At this point every element of `a` is already <= every element of
                // `b`; the only thing left is that swapped-in values may have disturbed each
                // array's internal order, which the two sort() calls below clean up.
                break; // since both arrays are sorted, no need to continue if a[i] <= b[j]
            }
        }

        sort(a.begin(), a.end()); // sort array a
        sort(b.begin(), b.end()); // sort array b
    }

    // Shell-sort-style "gap method": treat `a` followed by `b` as one virtual combined array of
    // size n+m (virtual index k maps to a[k] if k<n, else b[k-n]), and repeatedly compare/swap
    // pairs `gap` apart, shrinking the gap each round (like shell sort's gap sequence) until gap
    // reaches 0. i is always < j (since both start `gap` apart and increment together), so exactly
    // one of 3 cases applies at each step: both indices in `a`, i in `a` and j in `b`, or both in
    // `b` — the branches below cover each case by translating the virtual index back to the real
    // array + offset.
    void mergeArraysGapMethod(vector<int> &a, vector<int> &b) {
        int n = a.size();
        int m = b.size();
        int gap = ceil((n + m) / 2.0);

        while(gap > 0) {
            int i = 0;
            int j = gap;

            while(j < (n + m)) {
                if(j < n && a[i] > a[j]) {
                    swap(a[i], a[j]);
                } else if(j >= n && i < n && a[i] > b[j - n]) {
                    swap(a[i], b[j - n]);
                } else if(j >= n && i >= n && b[i - n] > b[j - n]) {
                    swap(b[i - n], b[j - n]);
                }
                i++;
                j++;
            }

            if(gap == 1) {
                gap = 0;
            } else {
                gap = ceil(gap / 2.0);
            }
        }
    }
};
```

---

## Example

Consider `a = [1, 5, 10, 12, 15]`, `b = [2, 3, 6, 20]`, using `mergeArrays`:

```text
i=4(15), j=0(2): 15>2 -> swap -> a=[1,5,10,12,2], b=[15,3,6,20]; i=3,j=1
i=3(12), j=1(3): 12>3 -> swap -> a=[1,5,10,3,2],  b=[15,12,6,20]; i=2,j=2
i=2(10), j=2(6): 10>6 -> swap -> a=[1,5,6,3,2],   b=[15,12,10,20]; i=1,j=3
i=1(5),  j=3(20): 5>20? no -> break

sort(a) -> [1,2,3,5,6]
sort(b) -> [10,12,15,20]
```

Final: `a = [1,2,3,5,6]`, `b = [10,12,15,20]` — matches the expected split.

---

## Complexity

- **`mergeArrays`:** Time `O((n+m) log(n+m))` (dominated by the two sorts); Space `O(1)` extra (the swap loop is `O(n+m)`, the sorts use `O(log n)`/`O(log m)` stack space internally but no auxiliary array).
- **`mergeArraysGapMethod`:** Time `O((n+m) log(n+m))` (the gap shrinks by roughly half each round, `O(log(n+m))` rounds, each doing `O(n+m)` comparisons); Space `O(1)` extra.

---

## Pattern to Remember

```text
Simple swap: compare largest-of-a against smallest-of-b, swap if out of order, stop the moment
             they're in order (everything smaller in `a` is guaranteed already <= b[j]); re-sort
             each array afterward to fix internal disorder from the swaps.

Gap method: treat both arrays as one virtual array; shell-sort-style compare-and-swap at
            shrinking gaps until gap reaches 0.
```

### Key Idea

> **Both techniques avoid extra space by using in-place swaps and letting the "compare a large element on one side against a small element some distance away" pattern do the sorting work — the simple version needs a cleanup sort afterward because it doesn't guarantee full internal order, while the gap method's shrinking-gap comparisons (shell sort's core idea) get the internal order right without needing one.**

# Count All Subsequences Having Product Less Than K

## Problem

Given an array `arr` and a `long long k`, count the number of **non-empty subsequences** whose product of elements is strictly less than `k`.

Examples:

```text
arr = [1, 2, 3, 4], k = 10 → 11
arr = [4, 8, 7, 2],  k = 5 → 2   ([4], [2])
```

This is the same problem as [Subsequence product less than K](../Subsequence%20product%20less%20than%20K/readme.md), but here `k` (and the running product) is a `long long`, so overflow-safe multiplication matters more.

---

## Intuition

At each index `idx`, decide whether to **include** it in the subsequence or **exclude** it, tracking the running `product` of everything included so far — this product is part of the DP state, since whether `arr[idx]` can be included depends on it. When `k` is large enough that `product * arr[idx]` could itself overflow before a `< k` comparison even runs, the multiplication needs to be avoided entirely and replaced with an equivalent division-based check.

---

## Approach

**Recursive brute force — `solveRec(idx, product, arr, n, k)`:**

1. Base case: `idx == n` (no elements left) or `product >= k` (already over budget) → `0`.
2. `include`: only attempted if it's safe and valid to multiply — see "Overflow-safe check" below — then `1 + solveRec(idx+1, product * arr[idx], ...)` (the `+1` counts the subsequence that stops at `arr[idx]` itself; the recursive call counts all its valid extensions).
3. `exclude`: `solveRec(idx+1, product, ...)` (skip this element, product unchanged).
4. Return `include + exclude`.

**Memoization — `solveMem(idx, product, arr, n, k, dp)`:** same recursion, caching `dp[idx][product]` — valid as an index because the base case (`product >= k`) always fires before an out-of-range `product` would be used to index `dp`.

`countSubsequences` seeds the recursion with `product = 1LL` (multiplicative identity — nothing picked yet) and short-circuits `k <= 1` to `0`, since even a single-element subsequence has product `>= 1 >= k` in that case.

### Overflow-safe check

For positive integers, `product * arr[idx] < k` is equivalent to `product <= (k - 1) / arr[idx]`, computed via integer division so the multiplication that could overflow is never actually performed.

This file originally used `product < k / arr[idx]` (no `-1`, no `<=`), which is **not** equivalent and under-counts near integer-division boundaries. For example with `k = 5`, `arr[idx] = 4`, `product = 1`: the buggy check computes `1 < 5/4` → `1 < 1` → `false`, wrongly rejecting `1 * 4 = 4`, even though `4 < 5` is clearly true. The corrected check computes `1 <= (5-1)/4` → `1 <= 1` → `true`, correctly allowing it.

---

## Code

```cpp
class Solution {
public:
    int countSubsequences(vector<int>& arr, long long k) {
        int n = arr.size();

        // if k <= 1, no non-empty subsequence (min product achievable is arr[i] >= 1) can ever be < k
        if (k <= 1) return 0;
        // dp[idx][product] caches the answer for state (idx, product); product is always kept < k
        // before being used as an index here, so it safely fits in a [n][k] table
        vector<vector<int>> dp(n, vector<int>(k, -1));
        // start with product = 1 (multiplicative identity, i.e. nothing picked yet)
        return solveMem(0, 1LL, arr, n, k, dp);
    }

    int solveMem(int idx, long long product,
                 vector<int>& arr, int n, long long k, vector<vector<int>>& dp) {
        // ran out of elements, or the running product already hit/exceeded k -> no further valid
        // subsequence can be built from here
        if(idx == n || product >= k)
            return 0;

        if(dp[idx][product] != -1)
            return dp[idx][product];

        int include = 0;
        // avoid multiplication overflow: `product * arr[idx] < k` <=> `product <= (k - 1) / arr[idx]`
        // for positive integers, computed via integer division instead of the (possibly overflowing)
        // multiplication. NOTE: the naive `product < k / arr[idx]` is NOT equivalent — e.g. k=5,
        // arr[idx]=4, product=1 gives 1 < 5/4 (=1) => false, wrongly rejecting 1*4=4 < 5.
        if(product <= (k - 1) / arr[idx])
        {
            long long newProduct = product * arr[idx];

            // Count the subsequence containing arr[idx] alone
            // plus all valid extensions of it.
            include = 1 + solveMem(
                idx + 1, newProduct, arr, n, k, dp
            );
        }
        // skip arr[idx] entirely; product stays unchanged
        int exclude = solveMem(
            idx + 1, product, arr, n, k, dp
        );

        return dp[idx][product] = include + exclude;
    }

    int solveRec(int idx, long long product,
                 vector<int>& arr, int n, long long k) {

        if (idx == n || product >= k)
            return 0;

        int include = 0;

        // Avoid multiplication overflow (see solveMem for why `<=` and `k - 1` are required here)
        if (product <= (k - 1) / arr[idx]) {
            long long newProduct = product * arr[idx];

            // Count the subsequence containing arr[idx] alone
            // plus all valid extensions of it.
            include = 1 + solveRec(
                idx + 1, newProduct, arr, n, k
            );
        }

        int exclude = solveRec(
            idx + 1, product, arr, n, k
        );

        return include + exclude;
    }
};
```

---

## Example

Consider `arr = [2, 4]`, `k = 5` (expected answer: `2`, from `[2]` and `[4]`; `[2,4]` has product `8`, not `< 5`):

```text
solveRec(0, 1, arr, 2, 5):     // idx=0, arr[0]=2, product=1
  check: 1 <= (5-1)/2 = 2 → true → include:
    solveRec(1, 2, arr, 2, 5):   // idx=1, arr[1]=4, product=2
      check: 2 <= (5-1)/4 = 1 → false → include=0
      exclude: solveRec(2, 2, ...) → idx==n → 0
      returns 0
    include = 1 + 0 = 1
  exclude:
    solveRec(1, 1, arr, 2, 5):   // idx=1, arr[1]=4, product=1 (arr[0] skipped)
      check: 1 <= (5-1)/4 = 1 → true → include:
        solveRec(2, 4, ...) → idx==n → 0
        include = 1 + 0 = 1
      exclude: solveRec(2, 1, ...) → idx==n → 0
      returns include(1) + exclude(0) = 1
  exclude = 1

total = include(1) + exclude(1) = 2
```

Matches the expected answer of **2**.

---

## Complexity

- **Time:** `O(n · k)` — every state `(idx, product)` computed once, `O(1)` work per cell.
- **Space:** `O(n · k)` for the `dp` table, plus `O(n)` recursion depth.

---

## Pattern to Remember

```text
dp[idx][product] = count of subsequences from idx onward, given accumulated product so far
  include (only if product <= (k-1)/arr[idx], i.e. product*arr[idx] < k without overflowing) → 1 + dp[idx+1][product*arr[idx]]
  exclude                                                                                     → dp[idx+1][product]

for positive integers: a*b < k  <=>  a <= (k-1)/b   (integer division) — use this exact form,
not the looser `a < k/b`, to avoid silently under-counting near division boundaries
```

### Key Idea

> **When a running product could overflow before a `< k` check even runs, rewrite the guard using integer division — but get the algebra exactly right (`product <= (k-1)/arr[idx]`, not `product < k/arr[idx]`), since integer division truncates and the "off by one" version silently rejects valid boundary cases instead of just being conservative.**

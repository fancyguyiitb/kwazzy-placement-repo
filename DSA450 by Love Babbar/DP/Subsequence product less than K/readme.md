# Count Subsequences with Product Less Than K

## Problem

Given an array `nums` and an integer `k`, count the number of **subsequences** whose product of elements is strictly less than `k`.

Examples:

```text
nums = [1, 2, 3, 4], k = 10 → 11
nums = [4, 8, 7, 2],  k = 5 → 2   ([4], [2])
```

---

## Intuition

At each index `idx`, decide whether to **include** it in the subsequence or **exclude** it, and count how many valid (product `< k`) subsequences result. The running `product` of everything included so far is part of the state, since whether the current element can be included depends on it (`product * nums[idx] < k`).

The recursion naturally counts the **empty subsequence** too (base case returns `1`), so the final answer subtracts `1` to exclude it.

---

## Approach

**Recursive brute force — `solveRec(idx, product, nums, k)`:**

1. Base case: `idx == nums.size()` → `1` (counts the empty subsequence reached at this point).
2. `exclude`: `solveRec(idx+1, product, nums, k)` (skip this element, product unchanged).
3. `include`: only valid if `product * nums[idx] < k` → `solveRec(idx+1, product * nums[idx], nums, k)`.
4. Return `include + exclude`.

**Memoization — `solveMem(idx, product, nums, k, dp)`:** same recursion, caching `dp[idx][product]` — valid because `product` is always kept `< k` before it's used as an index, so it fits in a `[idx][k]` table.

**Tabulation — `countSubsequences(nums, k)` (2D version):**

1. `dp[idx][product]` = number of subsequences (including empty) achievable from index `idx` onward, given `product` accumulated so far.
2. Fill bottom-up, `i` from `n-1` down to `0`, over every `product` from `0` to `k-1`:
   - `exclude = dp[i+1][product]`.
   - `include = dp[i+1][product * nums[i]]` if `product * nums[i] < k`, else `0`.
   - `dp[i][product] = include + exclude`.
3. Base row `dp[n][*]` is pre-filled with `1` (the empty-subsequence count at the end).
4. Return `dp[0][1] - 1` — start with `product = 1` (multiplicative identity), subtract `1` to drop the empty subsequence.

**Space-optimized tabulation — `countSubsequences(nums, k)` (1D version):**

Since row `i` only ever reads row `i+1`, two 1D arrays (`next` = row `i+1`, `curr` = row being built) replace the full 2D table, with `next = curr` after each `i` pass. Answer: `next[1] - 1`.

---

## Code

```cpp
class Solution {
public:

    int solveRec(int idx, int product,
                 vector<int>& nums, int k) {

        if (idx == nums.size())
            return 1; // Counts the empty subsequence

        // Exclude current element
        int exclude = solveRec(idx + 1, product, nums, k);

        int include = 0;

        if (product * nums[idx] < k) {
            include = solveRec(idx + 1,
                               product * nums[idx],
                               nums, k);
        }

        return include + exclude;
    }

    int solveMem(int idx, int product,
                 vector<int>& nums, int k,
                 vector<vector<int>>& dp) {

        if (idx == nums.size())
            return 1;

        if (dp[idx][product] != -1)
            return dp[idx][product];

        int exclude = solveMem(idx + 1,
                               product,
                               nums, k, dp);

        int include = 0;

        if (product * nums[idx] < k) {
            include = solveMem(idx + 1,
                               product * nums[idx],
                               nums, k, dp);
        }

        return dp[idx][product] = include + exclude;
    }

    int countSubsequences(vector<int>& nums, int k) {

        if (k <= 1)
            return 0;

        int n = nums.size();

        vector<vector<int>> dp(
            n + 1,
            vector<int>(k, 1)
        );

        for (int i = n - 1; i >= 0; i--) {

            for (int product = 0; product < k; product++) {

                // Exclude current element
                int exclude = dp[i + 1][product];

                int include = 0;

                if (product * nums[i] < k) {
                    include = dp[i + 1]
                                  [product * nums[i]];
                }

                dp[i][product] = include + exclude;
            }
        }

        // Remove empty subsequence
        return dp[0][1] - 1;
    }

    int countSubsequences(vector<int>& nums, int k) {

        if (k <= 1)
            return 0;

        int n = nums.size();

        vector<int> next(k, 1);
        vector<int> curr(k, 0);

        for (int i = n - 1; i >= 0; i--) {

            for (int product = 0; product < k; product++) {

                // Exclude current element
                int exclude = next[product];

                int include = 0;

                if (product * nums[i] < k) {
                    include = next[product * nums[i]];
                }

                curr[product] = include + exclude;
            }

            next = curr;
        }

        // Remove empty subsequence
        return next[1] - 1;
    }

    int countSubsequences(vector<int>& nums, int k) {

        if (k <= 1)
            return 0;

        vector<vector<int>> dp(
            n, vector<int>(k, -1)
        );

        // Subtract 1 to exclude empty subsequence
        return solveRec(0, 1, nums, k) - 1;
    }
};
```

---

## Example

Consider `nums = [2, 4]`, `k = 5` (`n = 2`):

```text
Base row (i=2): dp[2][product] = 1 for all product in [0, 4]

i=1 (nums[1]=4):
  product=0: exclude=dp[2][0]=1, 0*4=0<5 → include=dp[2][0]=1 → dp[1][0]=2
  product=1: exclude=dp[2][1]=1, 1*4=4<5 → include=dp[2][4]=1 → dp[1][1]=2
  product=2: exclude=dp[2][2]=1, 2*4=8<5? no → include=0 → dp[1][2]=1
  product=3: exclude=dp[2][3]=1, 3*4=12<5? no → include=0 → dp[1][3]=1
  product=4: exclude=dp[2][4]=1, 4*4=16<5? no → include=0 → dp[1][4]=1

i=0 (nums[0]=2):
  product=1: exclude=dp[1][1]=2, 1*2=2<5 → include=dp[1][2]=1 → dp[0][1]=3
```

`dp[0][1] - 1 = 3 - 1 = 2` → **2** valid subsequences: `[2]` and `[4]` (product `2*4=8` for `[2,4]` is not `< 5`).

---

## Complexity

- **Time:** `O(n·k)` — every state `(idx, product)` computed once, `O(1)` work per cell.
- **Space:** `O(n·k)` for the 2D `dp` table; `O(k)` for the space-optimized version's two rolling 1D arrays.

---

## Pattern to Remember

```text
dp[idx][product] = count of subsequences from idx onward (product so far = product), including the empty one
  exclude → dp[idx+1][product]
  include (only if product*nums[idx] < k) → dp[idx+1][product*nums[idx]]

answer = dp[0][1] - 1   (start product at 1, drop the empty subsequence)
```

### Key Idea

> **The running product becomes part of the DP state — since whether an element can be included depends on the accumulated product so far, not just the current index — and counting (not maximizing) means every valid branch adds up instead of taking a max.**

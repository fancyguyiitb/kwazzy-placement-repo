# Coin Change — Count Number of Ways

## Problem

Given an array `coins` of distinct coin denominations (unlimited supply of each) and a target `sum`, count the **number of distinct ways** to make `sum` using those coins. Order doesn't matter — `{1,2}` and `{2,1}` count as the same way.

Examples:

```text
coins = [1, 2, 3], sum = 4
→ 4 ways: {1,1,1,1}, {1,1,2}, {2,2}, {1,3}

coins = [2, 5, 3, 6], sum = 10
→ 5 ways
```

---

## Intuition

At each coin, we have a binary choice per unit of `sum` remaining: either **use this coin again** (since supply is unlimited) or **move on to the next coin permanently**. Since coins can repeat, "take the same coin" reduces only `target`, not the coin index; "move to the next coin" reduces only the index, not `target`.

Fixing the coin index while scanning left-to-right (rather than allowing revisits in either direction) is exactly what prevents counting the same combination in multiple orders — `{1,2}` is only ever built by taking coin `1` first then coin `2`, never the reverse, because once you commit to "another coin" you can't go back.

Two changing parameters (`idx`, `target`) → classic 2D DP.

---

## Approach

**Recursive brute force — `solve(idx, coins, target, cnt)`:**

1. Base cases: `target < 0` or `idx` out of bounds → dead end, return.
2. `target == 0` → found a valid combination, increment `cnt`, return.
3. Branch: recurse taking the **same coin again** (`target - coins[idx]`, same `idx`) and recurse taking **another coin** (`idx + 1`, same `target`).

**Memoization — `solveMem(idx, coins, target, dp)`:**

Same recursion, but cache `dp[idx][target]` so overlapping subproblems (same `idx`/`target` pair reached via different coin sequences) aren't recomputed.

**Tabulation — `count(coins, sum)`:**

1. `dp[i][j]` = number of ways to make sum `j` using coins from index `i` to `n-1`.
2. Base row: `dp[i][0] = 1` for all `i` — there's exactly one way to make sum `0` (pick nothing).
3. Fill bottom-up, `i` from `n-1` down to `0`, `j` from `1` to `sum`:
   - `sameCoin = dp[i][j - coins[i]]` (if `j - coins[i] >= 0`) — stay on coin `i`, reduce target.
   - `anotherCoin = dp[i+1][j]` — move past coin `i` entirely, target unchanged.
   - `dp[i][j] = sameCoin + anotherCoin`.
4. Answer is `dp[0][sum]`.

---

## Code

```cpp
class Solution {
  public:
    int count(vector<int>& coins, int sum) {
        // at every step, either take the same coin, or take another coin
        int n = coins.size();
        // idx can go from 0 to n-1, and target can go from 0 to sum
        // so we need a 2D dp array
        // dp[i][j] = number of ways to make sum j using coins[0..i-1]... i.e. coins[i] to coins[n-1]

        vector<vector<int>> dp(n + 1, vector<int>(sum + 1, 0));

        // initialize the first row with 1, because if target is 0, there is 1 way to make it
        for(int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }

        // tabulation: we start from the base case and build up to the target
        for(int i = n - 1; i >= 0; i--) {
            for(int j = 1; j <= sum; j++) {
                // take the same coin
                int sameCoin = 0;
                if(j - coins[i] >= 0)
                    sameCoin = dp[i][j - coins[i]];
                // take another coin
                int anotherCoin = dp[i + 1][j];
                dp[i][j] = sameCoin + anotherCoin;
            }
        }

        return dp[0][sum];
    }

    // memoization: idx and target are the changing parameters, so we use a 2D dp array
    int solveMem(int idx, vector<int>& coins, int target, vector<vector<int>> &dp) {
        if(target < 0 || idx >= coins.size())
            return 0;

        if(target == 0) {
            return 1;
        }

        if(dp[idx][target] != -1)
            return dp[idx][target];

        // take same coin
        int sameCoin = solveMem(idx, coins, target - coins[idx], dp);

        // take another coin
        int anotherCoin = solveMem(idx + 1, coins, target, dp);

        dp[idx][target] = sameCoin + anotherCoin;

        return dp[idx][target];
    }

    void solve(int idx, vector<int>& coins, int target, int &cnt) {
        if(target < 0 || idx >= coins.size())
            return;

        if(target == 0) {
            ++cnt;
            return;
        }

        // take same coin
        solve(idx, coins, target - coins[idx], cnt);

        // take another coin
        solve(idx + 1, coins, target, cnt);
    }
};
```

> **Space-optimization note:** the code comments claim space optimization isn't possible because "we need to access the previous row" — but that's not quite the blocker. `dp[i][j]` depends on `dp[i][j - coins[i]]` (**same row**, so a 1D array must update left-to-right within a row, same direction as the classic unbounded-knapsack 1D trick) and `dp[i+1][j]` (the row from the *previous* outer iteration). A single 1D array `dp[j]`, iterated `j` ascending inside each coin's pass, works fine here — `dp[j] += dp[j - coins[i]]` reuses already-updated same-row values (same coin reused) while the pre-loop `dp[j]` value still holds the previous row's contribution (another coin) before being overwritten. So this **can** be reduced to `O(sum)` space.

---

## Example

Consider `coins = [1, 2, 3], sum = 4` (`n = 3`):

```text
dp[i][0] = 1 for i = 0,1,2,3   (base row)
dp[3][j] = 0 for j > 0          (no coins left, can't make positive sum)

i=2 (coin=3):
  j=1: same=dp[2][-2]→0, another=dp[3][1]=0 → dp[2][1]=0
  j=2: same=0, another=dp[3][2]=0 → dp[2][2]=0
  j=3: same=dp[2][0]=1, another=dp[3][3]=0 → dp[2][3]=1
  j=4: same=dp[2][1]=0, another=dp[3][4]=0 → dp[2][4]=0

i=1 (coin=2):
  j=1: same=dp[1][-1]→0, another=dp[2][1]=0 → dp[1][1]=0
  j=2: same=dp[1][0]=1, another=dp[2][2]=0 → dp[1][2]=1
  j=3: same=dp[1][1]=0, another=dp[2][3]=1 → dp[1][3]=1
  j=4: same=dp[1][2]=1, another=dp[2][4]=0 → dp[1][4]=1

i=0 (coin=1):
  j=1: same=dp[0][0]=1, another=dp[1][1]=0 → dp[0][1]=1
  j=2: same=dp[0][1]=1, another=dp[1][2]=1 → dp[0][2]=2
  j=3: same=dp[0][2]=2, another=dp[1][3]=1 → dp[0][3]=3
  j=4: same=dp[0][3]=3, another=dp[1][4]=1 → dp[0][4]=4
```

`dp[0][4] = 4` → matches the 4 combinations listed in the Problem section.

---

## Complexity

- **Time:** `O(n * sum)` — one DP cell per `(idx, target)` pair, computed in `O(1)`.
- **Space:** `O(n * sum)` for the 2D table as written; reducible to `O(sum)` with the 1D optimization noted above.

---

## Pattern to Remember

```text
dp[i][j] = ways to make sum j using coins[i..n-1]
  = dp[i][j - coins[i]]   (reuse coin i, unlimited supply → same row)
  + dp[i+1][j]            (skip coin i entirely → next row)

base: dp[i][0] = 1 for all i   (empty selection makes sum 0)
```

### Key Idea

> **"Take the same coin again (same row) vs. move to the next coin (next row)" is the standard unbounded-knapsack recurrence — fixing traversal direction (never revisiting earlier coins) is what avoids counting permutations of the same combination multiple times.**

# Max Profit Buying and Selling Stock at Most K Times

## Problem

Given an array `prices` where `prices[i]` is the stock price on day `i`, and an integer `k`, find the **maximum profit** achievable by making **at most `k` transactions** (a transaction = one buy followed by one sell; you must sell before buying again — no holding more than one share at a time).

Examples:

```text
prices = [2, 4, 1], k = 2 → 2   (buy at 2, sell at 4; the 1 at the end isn't profitable to trade)
prices = [3, 2, 6, 5, 0, 3], k = 2 → 7   (buy at 2 sell at 6 = 4, buy at 0 sell at 3 = 3, total 7)
```

---

## Intuition

At each day, there are two possible "modes": either you're **free to buy** (not currently holding a share) or you're **holding a share and deciding whether to sell**. The DP state needs to track this mode alongside the day index and the remaining transaction budget: `(idx, buy, limit)`, where `buy == 1` means free-to-buy and `buy == 0` means currently holding.

A transaction only actually "completes" — and consumes one unit of `limit` — when you **sell**. Buying doesn't spend the budget (you're just entering a position that costs one future sell). This is why only the "sell today" branch decrements `limit`.

---

## Approach

**Recursive brute force — `solveRec(idx, buy, limit, prices)`:**

1. Base case: `idx >= prices.size()` (no days left) or `limit <= 0` (no transactions left to complete) → `0`.
2. If `buy == 1` (free to buy): either **buy today** (`-prices[idx] + solveRec(idx+1, 0, limit, prices)`, paying the price and switching to "holding") or **buy later** (`solveRec(idx+1, 1, limit, prices)`, skip today). Take the `max`.
3. If `buy == 0` (holding): either **sell today** (`prices[idx] + solveRec(idx+1, 1, limit-1, prices)`, receiving the price, switching back to "free to buy," and consuming one unit of `limit`) or **hold** (`solveRec(idx+1, 0, limit, prices)`, skip today). Take the `max`.

**Memoization — `solveMem(idx, buy, limit, prices, dp)`:** same recursion, caching `dp[idx][limit][buy]`.

**Tabulation — `solveTab(prices, limit)`:**

1. `dp[idx][lim][buy]` mirrors the recursive state. The table is default-initialized to `0`, and since the fill loop only ever writes `lim` from `1` to `limit` (never `lim = 0`), `dp[idx][0][*]` permanently stays `0` for every `idx` — automatically matching the `limit <= 0 -> 0` base case without an explicit pass.
2. Fill bottom-up, `idx` from `n-1` down to `0`, `lim` from `1` to `limit`, both `buy` values, using the same transition logic as `solveRec` but reading from `dp[idx+1][...]` instead of recursing.
3. Return `dp[0][limit][1]` (start of the array, full budget, free to buy).

**Space-optimized tabulation — `solveSpaceOptimised(prices, limit)`:**

Since row `idx` only ever reads row `idx+1`, two 2D arrays (`next` = row `idx+1`, `curr` = row being built) replace the full 3D table, with `next = curr` after each `idx` pass. `curr[0][*]` is never written (same reasoning as `solveTab`), so it correctly stays `0` throughout, matching the "no budget" base case.

---

## Code

```cpp
class Solution {
  public:
    int maxProfit(vector<int>& prices, int k) {
        return solveSpaceOptimised(prices, k);
    }

    int solveSpaceOptimised(vector<int>& prices, int limit) {
        int n = prices.size();

        vector<vector<int>> curr(limit + 1, vector<int>(2, 0));
        vector<vector<int>> next(limit + 1, vector<int>(2, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int lim = 1; lim <= limit; lim++) { //to avoid accessing 0 - 1 index
                for(int buy = 0; buy <= 1; buy++) {
                    int profit = 0;

                    if(buy) {
                        profit = max(
                            //buy today
                            -prices[idx] + next[lim][0],
                            //buy later
                            0 + next[lim][1]
                        );
                    }

                    else {
                        profit = max(
                            //sell today
                            prices[idx] + next[lim - 1][1],
                            0 + next[lim][0]
                        );
                    }

                    curr[lim][buy] = profit;
                }
            }
            
            next = curr;
        }

        return next[limit][1];
    }

    int solveTab(vector<int>& prices, int limit) {
        int n = prices.size();
        //we need 3D dp for this!
        // dp is default-initialized to 0 and lim=0 is never written below (loop starts at lim=1),
        // so dp[idx][0][*] permanently stays 0 for every idx — which correctly matches solveRec's
        // `limit <= 0 -> 0` base case without needing an explicit lim=0 pass
        vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(limit + 1, vector<int>(2, 0)));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int lim = 1; lim <= limit; lim++) { //to avoid accessing 0 - 1 index
                for(int buy = 0; buy <= 1; buy++) {
                    int profit = 0;

                    if(buy) {
                        profit = max(
                            //buy today
                            -prices[idx] + dp[idx + 1][lim][0],
                            //buy later
                            0 + dp[idx + 1][lim][1]
                        );
                    }

                    else {
                        profit = max(
                            //sell today
                            prices[idx] + dp[idx + 1][lim - 1][1],
                            0 + dp[idx + 1][lim][0]
                        );
                    }

                    dp[idx][lim][buy] = profit;
                }
            }
        }

        return dp[0][limit][1];
    }

    int solveMem(int idx, int buy, int limit, vector<int> &prices, vector<vector<vector<int>>> &dp) {
        //base case
        if(idx >= prices.size() || limit <= 0)
            return 0;

        if(dp[idx][limit][buy] != -1)
            return dp[idx][limit][buy];

        int profit = 0;

        if(buy) {
            profit = max(
                //buy today
                -prices[idx] + solveMem(idx + 1, 0, limit, prices, dp),
                //buy later
                0 + solveMem(idx + 1, 1, limit, prices, dp)
            );
        }

        else {
            profit = max(
                //sell today
                prices[idx] + solveMem(idx + 1, 1, limit - 1, prices, dp),
                0 + solveMem(idx + 1, 0, limit, prices, dp)
            );
        }

        return dp[idx][limit][buy] = profit;
    }

    // state: (idx, buy, limit)
    //   buy == 1: not currently holding a stock (free to buy)
    //   buy == 0: currently holding a stock (must decide whether to sell)
    //   limit: number of COMPLETE buy+sell transactions still allowed to be started from here on —
    //   buying doesn't consume it (only entering a position), selling does (it completes the trade),
    //   which is why only the "sell today" branch below passes `limit - 1` onward.
    int solveRec(int idx, int buy, int limit, vector<int> &prices) {
        //base case
        if(idx >= prices.size() || limit <= 0)
            return 0;
        //profit vairable to return
        int profit = 0;

        if(buy) {
            profit = max(
                //buy today
                -prices[idx] + solveRec(idx + 1, 0, limit, prices),
                //buy later
                0 + solveRec(idx + 1, 1, limit, prices)
            );
        }

        else {
            profit = max(
                //sell today (this trade is what actually consumes one unit of `limit`)
                prices[idx] + solveRec(idx + 1, 1, limit - 1, prices),
                0 + solveRec(idx + 1, 0, limit, prices)
            );
        }

        return profit;
    }
};
```

---

## Example

Consider `prices = [2, 4, 1]`, `k = 2` (expected answer: `2`, from buying at `2` and selling at `4`):

```text
idx=2 (price=1):
  lim=1,buy=1: max(-1+f(3,0,1)=-1, 0+f(3,1,1)=0) = 0
  lim=1,buy=0: max(1+f(3,1,0)=1,   0+f(3,0,1)=0) = 1
  lim=2,buy=1: max(-1+f(3,0,2)=-1, 0+f(3,1,2)=0) = 0
  lim=2,buy=0: max(1+f(3,1,1)=1,   0+f(3,0,2)=0) = 1

idx=1 (price=4):
  lim=1,buy=1: max(-4+f(2,0,1)=-4+1=-3, 0+f(2,1,1)=0) = 0
  lim=1,buy=0: max(4+f(2,1,0)=4+0=4 [limit-1=0 -> base case 0], 0+f(2,0,1)=0+1=1) = 4
  lim=2,buy=1: max(-4+f(2,0,2)=-4+1=-3, 0+f(2,1,2)=0) = 0
  lim=2,buy=0: max(4+f(2,1,1)=4+0=4, 0+f(2,0,2)=0+1=1) = 4

idx=0 (price=2):
  lim=2,buy=1: max(-2+f(1,0,2)=-2+4=2, 0+f(1,1,2)=0+0=0) = 2
```

`maxProfit` returns **2** — buy at day `0` (price `2`), sell at day `1` (price `4`).

---

## Complexity

- **Time:** `O(n · k)` for the memoized/tabulated versions — each of the `O(n·k)` states computed once. The plain `solveRec` is exponential without memoization.
- **Space:** `O(n · k)` for `solveTab`'s full 3D table; `O(k)` for `solveSpaceOptimised`'s two rolling 2D layers.

---

## Pattern to Remember

```text
state: (idx, buy, limit)
  buy==1 (free to buy): max(-prices[idx] + f(idx+1, 0, limit),   f(idx+1, 1, limit))
  buy==0 (holding):      max( prices[idx] + f(idx+1, 1, limit-1), f(idx+1, 0, limit))
  limit <= 0 or idx out of bounds -> 0

only SELLING consumes a unit of `limit` — buying just opens a position
```

### Key Idea

> **A "holding vs. not holding" flag is what turns a single stock-trading DP into a state machine — the extra `limit` dimension bounds how many times the machine can transition all the way from "not holding" through "holding" back to "not holding" (one full buy-sell cycle), and only the sell transition is what actually spends that budget.**

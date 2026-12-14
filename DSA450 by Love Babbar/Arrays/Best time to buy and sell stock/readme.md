# Best Time to Buy and Sell Stock

## Problem

Given an array `prices` where `prices[i]` is the stock price on day `i`, find the **maximum profit** achievable from a **single buy followed by a single sell** (buy must happen before sell). If no profit is possible, return `0`.

Examples:

```text
prices = [7, 1, 5, 3, 6, 4] → 5   (buy at 1, sell at 6)
prices = [7, 6, 4, 3, 1]    → 0   (prices only fall, no profitable trade exists)
```

---

## Intuition

For any day considered as the "sell" day, the best possible profit is `price[sellDay] - (cheapest price seen on any earlier day)`. So instead of checking every buy/sell pair (`O(n^2)`), a single pass suffices: track the **minimum price seen so far** as a running value, and at each day, check what profit selling *today* against that minimum would yield. Only the running minimum needs to be remembered — not every individual past price — since selling today can only ever pair profitably with the single cheapest earlier buy price.

---

## Approach

1. `minPriceSoFar = INT_MAX` (no valid buy price seen yet), `maxProfitSoFar = 0` (not trading at all is always a valid, zero-profit fallback).
2. For each `price` in `prices`:
   - Update `minPriceSoFar = min(minPriceSoFar, price)` — track the cheapest price seen up to and including today.
   - Update `maxProfitSoFar = max(maxProfitSoFar, price - minPriceSoFar)` — check what selling *today* against the best buy price so far would yield, and keep the best found.
3. Return `maxProfitSoFar`.

---

## Code

```cpp
class Solution {
public:
    // single pass: at every price, ask "if I had to sell today, what's the best profit, given the
    // cheapest buy price seen so far?" — tracking only the running minimum (not every past price)
    // is enough, since selling today can only ever be paired with the CHEAPEST earlier buy price.
    int maxProfit(vector<int>& prices) {
        int minPriceSoFar = INT_MAX;
        int maxProfitSoFar = 0; // 0 = never buying/selling is always a valid (zero-profit) option

        for(int price : prices) {
            minPriceSoFar = min(minPriceSoFar, price);
            maxProfitSoFar = max(maxProfitSoFar, price - minPriceSoFar);
        }

        return maxProfitSoFar;
    }
};
```

---

## Example

Consider `prices = [7, 1, 5, 3, 6, 4]`:

```text
price=7: minPriceSoFar=min(INF,7)=7;  maxProfitSoFar=max(0,7-7)=0
price=1: minPriceSoFar=min(7,1)=1;    maxProfitSoFar=max(0,1-1)=0
price=5: minPriceSoFar=min(1,5)=1;    maxProfitSoFar=max(0,5-1)=4
price=3: minPriceSoFar=min(1,3)=1;    maxProfitSoFar=max(4,3-1)=4
price=6: minPriceSoFar=min(1,6)=1;    maxProfitSoFar=max(4,6-1)=5
price=4: minPriceSoFar=min(1,4)=1;    maxProfitSoFar=max(5,4-1)=5
```

`maxProfit` returns **5** — buy at price `1` (day 1), sell at price `6` (day 4).

---

## Complexity

- **Time:** `O(n)` — single pass over `prices`.
- **Space:** `O(1)` — two running scalar variables.

---

## Pattern to Remember

```text
minPriceSoFar = INF, maxProfitSoFar = 0
for price in prices:
  minPriceSoFar = min(minPriceSoFar, price)
  maxProfitSoFar = max(maxProfitSoFar, price - minPriceSoFar)
```

### Key Idea

> **Only the single best "buy so far" ever matters for evaluating today as a sell day — there's no need to remember every historical price, just the running minimum, which turns an apparent all-pairs comparison into one linear pass.**

# Buy Maximum Stocks

## Problem

Given stock prices for `n` days and a total budget `k`, with the rule that at most `i` stocks can be bought **on day `i`** (1-indexed), find the maximum total number of stocks that can be bought without exceeding the budget.

Example:

```text
price = [10, 7, 19], k = 45
→ max stocks = 4
  (day 2 costs 7, cap 2: buy 2 for 14; day 1 costs 10, cap 1: buy 1 for 10; day 3 costs 19,
   cap 3: only 21 left, buy 1 for 19; total bought = 2+1+1 = 4)
```

---

## Intuition

To maximize the *number* of stocks bought within a fixed budget, every unit of money should go toward the cheapest stock available first — a unit spent on a cheaper stock always buys at least as many units as that same money spent on a pricier one, so there's never a reason to prefer a pricier day while a cheaper one still has room left in its daily cap and the budget isn't exhausted. The only wrinkle versus plain "buy the cheapest stock as much as possible" is the day-specific cap: day `i` can supply at most `i` stocks, no matter how cheap it is.

---

## Approach

1. Pair each day's price with its 1-based day number (which doubles as that day's purchase cap): `(price[i], i+1)`.
2. Sort these pairs by price ascending.
3. Greedily walk through them cheapest-first: for each `(price, cap)`, if buying the *entire* cap fits the remaining budget, buy all of it and deduct the cost. Otherwise, the budget runs out partway through this day — buy as many as `k / price` (integer division) affords, and stop (no money left for anything pricier).
4. Return the total count bought.

---

## Code

```cpp
class Solution {
  public:
    // Rule: on day i (1-indexed), at most i stocks can be bought at that day's price. To maximize
    // the total NUMBER of stocks bought within budget k, greedily spend on the CHEAPEST available
    // stock first, buying up to its day's cap, before touching any pricier stock — spending a unit
    // of money on a cheaper stock always buys at least as many units as spending it on a pricier
    // one, so there's never a reason to prefer a pricier day while a cheaper one still has
    // capacity left and the budget hasn't run out. This greedy ordering is what makes the result
    // provably optimal.
    int buyMaximumProducts(int k, vector<int> price) {
        vector<pair<int, int>> priceWithIndex; // pair of price and index
        for(int i = 0; i < price.size(); i++) {
            priceWithIndex.push_back({price[i], i + 1}); // store price and 1-based index (day i can buy at most i stocks)
        }
        // Sort by price in ascending order
        sort(priceWithIndex.begin(), priceWithIndex.end());
        int count = 0;
        for(auto p : priceWithIndex) {
            int price = p.first;
            int maxQuantity = p.second; // the cap for this day (equal to its 1-based day number)

            if(price * maxQuantity <= k) { // can buy all maxQuantity
                count += maxQuantity;
                k -= price * maxQuantity;
            } else { // budget runs out partway through this day's cap
                int quantityCanBuy = k / price; // integer division
                count += quantityCanBuy;
                break; // no more money left
            }

        }
        return count;
    }
};
```

---

## Example

Consider `price = [10, 7, 19]`, `k = 45`:

```text
priceWithIndex = [(10,1), (7,2), (19,3)]
sorted by price: [(7,2), (10,1), (19,3)]

(7,2): cost to buy all 2 = 14 <= 45 -> buy all 2. count=2, k=45-14=31
(10,1): cost to buy all 1 = 10 <= 31 -> buy all 1. count=3, k=31-10=21
(19,3): cost to buy all 3 = 57 <= 21? no -> quantityCanBuy = 21/19 = 1. count=4. stop.
```

`buyMaximumProducts(45, [10,7,19])` returns **4**.

---

## Complexity

- **Time:** `O(n log n)` — dominated by the sort; the greedy pass itself is `O(n)`.
- **Space:** `O(n)` for `priceWithIndex`.

---

## Pattern to Remember

```text
buyMaximumProducts(k, price):
  pairs = [(price[i], cap=i+1) for i in range(n)]
  sort pairs by price ascending
  count = 0
  for (price, cap) in pairs:
    if price * cap <= k: count += cap; k -= price * cap
    else: count += k / price; break
  return count
```

### Key Idea

> **To maximize quantity bought under a budget, always exhaust the cheapest available option first — this "cheapest first" greedy is optimal for any budget-allocation problem where the goal is total units bought (not total value), and any per-source quantity caps are simply applied as an upper bound at each step rather than changing the overall ordering strategy.**

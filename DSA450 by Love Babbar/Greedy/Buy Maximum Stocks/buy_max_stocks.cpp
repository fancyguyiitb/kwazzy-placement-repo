#include <bits/stdc++.h>
using namespace std;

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

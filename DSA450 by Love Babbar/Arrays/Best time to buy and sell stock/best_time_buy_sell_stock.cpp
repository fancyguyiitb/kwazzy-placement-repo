#include <bits/stdc++.h>
using namespace std;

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
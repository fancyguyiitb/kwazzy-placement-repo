#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    int maxProfit(vector<int> &prices) {
        // code here
        return solveRec(0, 1, 2, prices);
    }

    int solveRec(int idx, int &buy, int limit, vector<int> &prices) {
        //base cases
        if(idx >= prices.size() || limit <= 0)
            return 0;

        int profit = 0;

        //buy today, sell later
        if(buy) {
            profit = max(
                //buy today
                -prices[idx] + solveRec(idx + 1, 0, limit, prices),
                //dont buy today
                0 + solveRec(idx + 1, 1, limit, prices)
            );
        }

        else {
            profit = max(
                //sell today
                prices[idx] + solveRec(idx + 1, 1, limit - 1, prices),
                //sell at a later day
                0 + solveRec(idx + 1, 0, limit, prices)
            );
        }

        return profit;
    }
};
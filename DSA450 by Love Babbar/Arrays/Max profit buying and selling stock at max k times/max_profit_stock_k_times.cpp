#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int maxProfit(vector<int>& prices, int k) {
        // int n = prices.size();
        // //we need 3D dp for this!
        // vector<vector<vector<int>>> dp(n, vector<vector<int>>(k + 1, vector<int>(2, -1)));
        return solveSpaceOptimised(prices, k);
    }

    int solveSpaceOptimised(vector<int>& prices, int limit) {
        int n = prices.size();
        //we need 3D dp for this!
        // vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(limit + 1, vector<int>(2, 0)));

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
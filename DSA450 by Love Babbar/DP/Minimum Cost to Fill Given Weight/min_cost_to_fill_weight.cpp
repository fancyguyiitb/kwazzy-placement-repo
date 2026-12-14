class Solution {
  public:
    int minimumCost(vector<int> &cost, int w) {
        // int n = cost.size();
        // vector<vector<int>> dp(n, vector<int>(w + 1, -1));

        int ans = solveTab(cost, w);
        return ans == INT_MAX ? -1 : ans;
    }

    int solveTab(vector<int> &cost, int w) {
        int n = cost.size();
        vector<vector<int>> dp(n + 1, vector<int>(w + 1, INT_MAX));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int wt = 0; wt <= w; wt++) {
                //base case: if wt == 0, answer is 0 always, as we already have exhausted our weight limit
                if(wt == 0) {
                    dp[idx][wt] = 0;
                    continue;
                }
                
                //initialise with NT_MAX, as what if this pack is not enough?
                int samePack = INT_MAX;
                //we can include this pack of oranges, or maybe some other
                if(cost[idx] != -1) {
                    //must fit within the sack
                    if(idx + 1 <= wt) {
                        int temp = dp[idx][wt - idx - 1];
                        //check for overflow
                        if(temp != INT_MAX)
                            samePack = cost[idx] + temp;
                    }
                }

                int diffPack = dp[idx + 1][wt];
                //it already maintains minimum cost to make exactly w using packet types from idx onward.
                dp[idx][wt] = min(samePack, diffPack);
            }
        }

        return dp[0][w];
    }

    int solveMem(int idx, vector<int> &cost, int w, vector<vector<int>> &dp) {
        //base case: foudn exactly w weight oranges
        if(w == 0)
            return 0;

        //base case: index out of bounds but still we didnt meet the weight target
        if(idx >= cost.size())
            return INT_MAX;

        if(dp[idx][w] != -1)
            return dp[idx][w];

        //initialise with NT_MAX, as what if this pack is not enough?
        int samePack = INT_MAX;
        //we can include this pack of oranges, or maybe some other
        if(cost[idx] != -1) {
            //must fit within the sack
            if(idx + 1 <= w) {
                int temp = solveMem(idx, cost, w - idx - 1, dp);
                //check for overflow
                if(temp != INT_MAX)
                    samePack = cost[idx] + temp;
            }
        }

        int diffPack = solveMem(idx + 1, cost, w, dp);
        //it already maintains minimum cost to make exactly w using packet types from idx onward.
        return dp[idx][w] = min(samePack, diffPack);
    }

    int solveRec(int idx, vector<int> &cost, int w) {
        //base case: foudn exactly w weight oranges
        if(w == 0)
            return 0;

        //base case: index out of bounds but still we didnt meet the weight target
        if(idx >= cost.size())
            return INT_MAX;

        //initialise with NT_MAX, as what if this pack is not enough?
        int samePack = INT_MAX;
        //we can include this pack of oranges, or maybe some other
        if(cost[idx] != -1) {
            //must fit within the sack
            if(idx + 1 <= w) {
                int temp = solveRec(idx, cost, w - idx - 1);
                //check for overflow
                if(temp != INT_MAX)
                    samePack = cost[idx] + temp;
            }
        }

        int diffPack = solveRec(idx + 1, cost, w);
        //it already maintains minimum cost to make exactly w using packet types from idx onward.
        return min(samePack, diffPack);
    }
};

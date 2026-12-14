class Solution {
  public:
    //solve(eggs, floors): minimum number of drops neededin the worst case to determine the asnwer using eggs and floors floors
    int eggDrop(int n, int k) {
        // code here
        // vector<vector<int>> dp(n + 1, vector<int>(k + 1, -1));
        return solveTab(n, k);
    }

    int solveTab(int eggs, int floors) {
        vector<vector<int>> dp(eggs + 1, vector<int>(floors + 1, 0));

        for(int egg = 1; egg <= eggs; egg++) {

            for(int x = 1; x <= floors; x++) {

                // Base cases
                if(x == 1) {
                    dp[egg][x] = 1;
                    continue;
                }

                if(egg == 1) {
                    dp[egg][x] = x;
                    continue;
                }

                int ans = INT_MAX;

                // Try dropping from every floor f
                for(int f = 1; f <= x; f++) {

                    // Egg breaks
                    int breaks = dp[egg - 1][f - 1];

                    // Egg survives
                    int survives = dp[egg][x - f];

                    int worstCase = 1 + max(breaks, survives);

                    ans = min(ans, worstCase);
                }

                dp[egg][x] = ans;
            }
        }

        return dp[eggs][floors];
    }

    int solveMem(int eggs, int floors, vector<vector<int>> dp) {
      //base case: no floors -> no drops
      if(floors == 0)
        return 0;
      //if we have just one floor, we only need one drop
      if(floors == 1)
        return 1;

      //if we only have 1 egg, we must drop from every floor in worst case
      if(eggs == 1)
        return floors;

      if(dp[eggs][floors] != -1)
        return dp[eggs][floors];

      int ans = INT_MAX;

      //try dropping from every floor
      for(int x = 1; x <= floors; x++) {
        //if egg breask from current floor
        int breaks = solveMem(eggs - 1, x - 1, dp);
        //if egg survives from current floor
        int survives = solveMem(eggs, floors - x, dp);

        int worstCase = 1 + max(breaks, survives);

        ans = min(ans, worstCase);
      }

      return dp[eggs][floors] = ans;
    }

    int solveRec(int eggs, int floors) {
      //base case: no floors -> no drops
      if(floors == 0)
        return 0;
      //if we have just one floor, we only need one drop
      if(floors == 1)
        return 1;

      //if we only have 1 egg, we must drop from every floor in worst case
      if(eggs == 1)
        return floors;

      int ans = INT_MAX;

      //try dropping from every floor
      for(int x = 1; x <= floors; x++) {
        //if egg breask from current floor
        int breaks = solveRec(eggs - 1, x - 1);
        //if egg survives from current floor
        int survives = solveRec(eggs, floors - x);

        int worstCase = 1 + max(breaks, survives);

        ans = min(ans, worstCase);
      }

      return ans;
    }
};
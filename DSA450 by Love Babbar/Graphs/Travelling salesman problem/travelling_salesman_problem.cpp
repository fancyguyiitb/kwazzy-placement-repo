#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    int tsp(vector<vector<int>>& cost) {
        // code here
        int n = cost.size();
        //cost[i][j] = cost to go from city i to city j, total cities = n
        vector<vector<int>> dp(n, vector<int>(1 << n, -1));

        //we have to visit each city exactly once, and return back to starting city
        return solveTab(cost);
    }

    int solveTab(vector<vector<int>>& cost) {

        int n = cost.size();

        if (n == 1)
            return 0;

        int totalMasks = 1 << n;

        vector<vector<int>> dp(
            n, vector<int>(totalMasks, INT_MAX)
        );

        // Start at city 0, with only city 0 visited
        dp[0][1] = 0;

        for (int mask = 1; mask < totalMasks; mask++) {

            for (int curr = 0; curr < n; curr++) {

                // Current city must be part of the visited set
                if ((mask & (1 << curr)) == 0)
                    continue;

                // Avoid INT_MAX overflow
                if (dp[curr][mask] == INT_MAX)
                    continue;

                for (int city = 0; city < n; city++) {

                    // Skip already visited cities
                    if ((mask & (1 << city)) != 0)
                        continue;

                    int newMask = mask | (1 << city);

                    dp[city][newMask] = min(
                        dp[city][newMask],
                        dp[curr][mask] + cost[curr][city]
                    );
                }
            }
        }

        int fullMask = totalMasks - 1;
        int minCost = INT_MAX;

        // Finish at any city except 0, then return to 0
        for (int i = 1; i < n; i++) {

            if (dp[i][fullMask] == INT_MAX)
                continue;

            minCost = min(
                minCost,
                dp[i][fullMask] + cost[i][0]
            );
        }

        return minCost;
    }

    int solveMem(int curr, int mask, vector<vector<int>>& cost, int n, vector<vector<int>>& dp) {
      //base case when all cityies are visited, we return to starting city
      if(mask == (1 << n) - 1) { //if all n bits are set to 1, means all cities are visited
        return cost[curr][0];
      }
      if(dp[curr][mask] != -1) {
        return dp[curr][mask];
      }
      int minCost = INT_MAX;

      //for each city, we check if it is visited or not, if not we visit it and calculate the cost
      // 1 << 0 = 0001  // city 0
      // 1 << 1 = 0010  // city 1
      // 1 << 2 = 0100  // city 2
      // 1 << 3 = 1000  // city 3
      for(int city = 0; city < n; city++) {
        if((mask & (1 << city)) == 0) { //checks if city is visited or not
          //if city is not visited, we visit it and calculate the cost
          int newCost = cost[curr][city] + solveMem(city, mask | (1 << city), cost, n, dp);
          minCost = min(minCost, newCost);
        }
      }
      return dp[curr][mask] = minCost;
    }

    int solveRec(int curr, int mask, vector<vector<int>>& cost, int n) {
      //base case when all cityies are visited, we return to starting city
      if(mask == (1 << n) - 1) { //if all n bits are set to 1, means all cities are visited
        return cost[curr][0];
      }
      int minCost = INT_MAX;

      //for each city, we check if it is visited or not, if not we visit it and calculate the cost
      // 1 << 0 = 0001  // city 0
      // 1 << 1 = 0010  // city 1
      // 1 << 2 = 0100  // city 2
      // 1 << 3 = 1000  // city 3
      for(int city = 0; city < n; city++) {
        if((mask & (1 << city)) == 0) { //checks if city is visited or not
          //if city is not visited, we visit it and calculate the cost
          int newCost = cost[curr][city] + solveRec(city, mask | (1 << city), cost, n);
          minCost = min(minCost, newCost);
        }
      }
      return minCost;
    }
};
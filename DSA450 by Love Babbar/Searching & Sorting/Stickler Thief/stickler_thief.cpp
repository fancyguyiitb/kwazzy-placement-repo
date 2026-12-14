#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int findMaxSum(vector<int>& arr) {
        // int n = arr.size();
        // vector<int> dp(n, -1);
        // return solveMem(0, arr, dp);
        return solveSpaceOpt(arr);
    }

    int solveSpaceOpt(vector<int> &arr) {
        int n = arr.size();
        int next2 = 0; //dp[idx+2]
        int next1 = 0; //dp[idx+1]
        int curr = 0; //dp[idx]

        for(int idx = n - 1; idx >= 0; idx--) {
            //take curr idx
            int incl = arr[idx] + next2; //since we cannot take adjacent elements, we skip the next index
            //dont take curr idx
            int excl = 0 + next1;

            curr = max(incl, excl);
            next2 = next1;
            next1 = curr;
        }

        return curr;
    }

    int solveTab(vector<int> &arr) {
        int n = arr.size();
        vector<int> dp(n + 2, 0); //we need to go up to idx+2, so we need to make dp of size n+2

        for(int idx = n - 1; idx >= 0; idx--) {
            //take curr idx
            int incl = arr[idx] + dp[idx + 2]; //since we cannot take adjacent elements, we skip the next index
            //dont take curr idx
            int excl = 0 + dp[idx + 1];

            dp[idx] = max(incl, excl);
        }

        return dp[0];
    }

    int solveMem(int idx, vector<int> &arr, vector<int> &dp) {
        if(idx >= arr.size())
            return 0;

        if(dp[idx] != -1)
            return dp[idx];

        //take curr idx
        int incl = arr[idx] + solveMem(idx + 2, arr, dp); //since we cannot take adjacent elements, we skip the next index
        //dont take curr idx
        int excl = 0 + solveMem(idx + 1, arr, dp);

        return dp[idx] = max(incl, excl);
    }

    int solveRec(int idx, vector<int> &arr) {
        if(idx >= arr.size())
            return 0;

        //take curr idx
        int incl = arr[idx] + solveRec(idx + 2, arr); //since we cannot take adjacent elements, we skip the next index
        //dont take curr idx
        int excl = 0 + solveRec(idx + 1, arr);

        return max(incl, excl);
    }
};
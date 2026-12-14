#include <bits/stdc++.h>
class Solution {
  public:
    int solveWordWrap(vector<int> arr, int k) {
        // int n = arr.size();
        // vector<vector<int>> dp(n, vector<int>(k + 1, -1));
        return solveTab(arr, k);
    }

    int solveTab(vector<int> arr, int k) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int spacesUsed = 0; spacesUsed <= k; spacesUsed++) {
                
                int sameLine = INT_MAX, nextLine = INT_MAX;

                int newSpace;
                if(spacesUsed == 0)
                    newSpace = arr[idx];
                else    
                    newSpace = spacesUsed + 1 + arr[idx];

                if(newSpace <= k)
                    sameLine = dp[idx + 1][newSpace];

                if(spacesUsed > 0) {
                    int remaining = k - spacesUsed;
                    nextLine = remaining * remaining  + dp[idx + 1][arr[idx]];
                }

                dp[idx][spacesUsed] = min(sameLine, nextLine);
            }
        }

        return dp[0][0];
    }

    int solveMem(int idx, int spacesUsed, vector<int> &arr, int k, vector<vector<int>> &dp) {
        //base case: all places, return 0
        if(idx >= arr.size())
            return 0;
        
        if(dp[idx][spacesUsed] != -1)
            return dp[idx][spacesUsed];

        int sameLine = INT_MAX, nextLine = INT_MAX;

        int newSpace;
        if(spacesUsed == 0)
            newSpace = arr[idx];
        else    
            newSpace = spacesUsed + 1 + arr[idx];

        if(newSpace <= k)
            sameLine = solveMem(idx + 1, newSpace, arr, k, dp);

        if(spacesUsed > 0) {
            int remaining = k - spacesUsed;
            nextLine = remaining * remaining  + solveMem(idx + 1, arr[idx], arr, k, dp);
        }

        return dp[idx][spacesUsed] = min(sameLine, nextLine);
    }

    int solveRec(int idx, int spacesUsed, vector<int> &arr, int k) {
        //base case
        if(idx >= arr.size())
            return 0;

        int sameLine = INT_MAX, nextLine = INT_MAX;

        //add current word to existing line
        int newSpaces;

        //if this is first word, we dont add 1 yet
        if(spacesUsed == 0)
            newSpaces = arr[idx];
        else    
            newSpaces = spacesUsed + 1 + arr[idx];

        //if the current word fits in current line,
        if(newSpaces <= k)
            sameLine = solveRec(idx + 1, newSpaces, arr, k);

        // Break the current line and start a new line
        // Only possible if the current line isn't empty
        if(spacesUsed > 0) {
            int remaining = k - spacesUsed;
            nextLine = remaining * remaining + solveRec(idx + 1, arr[idx], arr, k);
        }

        //return minimum cost
        return min(sameLine, nextLine);
    }
};
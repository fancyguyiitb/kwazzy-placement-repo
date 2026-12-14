#include <bits/stdc++.h>
class Solution {
  public:
    int solveWordWrap(vector<int> arr, int k) {
        // int n = arr.size();
        // vector<vector<int>> dp(n, vector<int>(k + 1, -1));
        return solveTab(arr, k);
    }

    // dp[idx][spacesUsed] mirrors solveRec(idx, spacesUsed); dp[n][*] stays 0 (the base row),
    // matching the "no words left, no cost" base case. Assumes every word length is <= k (a word
    // longer than the line width can never legally start its own line, and this implementation
    // doesn't special-case that — a standard assumption for this classic problem).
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

    // state: (idx, spacesUsed) — idx is the next word still to be placed, spacesUsed is how many
    // characters (words + single spaces between them) are already committed on the CURRENT line
    // being built (0 means the current line is still empty / about to start with word idx).
    // At each word, there are two choices: (a) append it to the current line if it still fits, or
    // (b) close off the current line (paying a penalty for its leftover space) and start a new
    // line with this word. The last line is never penalized, since idx reaching arr.size() (no
    // words left) returns 0 immediately, regardless of how much of that final line is unused.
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
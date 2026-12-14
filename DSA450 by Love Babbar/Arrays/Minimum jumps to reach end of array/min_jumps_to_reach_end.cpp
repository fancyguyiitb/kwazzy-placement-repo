#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        int minJumpsToReachEnd(vector<int> &arr) {
            int n = arr.size();
            // a single-element array is already "at the end" (index 0 is the last index), so 0
            // jumps are needed — this must be checked BEFORE the arr[0]==0 check below, otherwise
            // e.g. arr = [0] would incorrectly report -1 (unreachable) instead of 0
            if(n == 1) return 0;
            //base case
            if(arr[0] == 0) return -1; //if first element is 0, we can't move anywhere
            int ans = solveRec(0, arr, n);
            return ans == INT_MAX ? -1 : ans; //if ans is INT_MAX, it means we can't reach the end
        }

        int solveMem(int idx, vector<int> &arr, int n, vector<int> &dp) {
            if(idx >= n - 1) return 0; //if we have reached the end, return 0
            if(arr[idx] == 0) return INT_MAX; //if we can't move from this index, return INT_MAX
            if(dp[idx] != -1) return dp[idx]; //if we have already calculated the answer for this index, return it

            int minJumps = INT_MAX;

            for(int jump = 1; jump <= arr[idx]; jump++) {
                int nextIdx = idx + jump;
                if(nextIdx < n) {
                    int jumps = solveMem(nextIdx, arr, n, dp);

                    if(jumps != INT_MAX) {
                        minJumps = min(minJumps, jumps + 1); //add 1 for the current jump
                    }
                }
            }

            return dp[idx] = minJumps; //store the answer in dp array and return it
        }

        int solveRec(int idx, vector<int> &arr, int n) {
            if(idx >= n - 1) return 0; //if we have reached the end, return 0
            if(arr[idx] == 0) return INT_MAX; //if we can't move from this index, return INT_MAX

            int minJumps = INT_MAX;

            for(int jump = 1; jump <= arr[idx]; jump++) {
                int nextIdx = idx + jump;
                if(nextIdx < n) {
                    int jumps = solveRec(nextIdx, arr, n);

                    if(jumps != INT_MAX) {
                        minJumps = min(minJumps, jumps + 1); //add 1 for the current jump
                    }
                }
            }

            return minJumps;
        }
};
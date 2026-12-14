#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    int maxProfit(vector<vector<int>> &jobs) {

        // Sort jobs by starting time
        sort(jobs.begin(), jobs.end());

        // Tabulation
        return solveTab(jobs);
    }


    // ---------------------------------------------------------
    // TABULATION - O(n^2)
    // ---------------------------------------------------------

    int solveTab(vector<vector<int>> &jobs) {

        int n = jobs.size();

        // dp[idx] = maximum profit obtainable from idx onwards
        vector<int> dp(n + 1, 0);

        for(int idx = n - 1; idx >= 0; idx--) {

            int currJobStart = jobs[idx][0];
            int currJobEnd = jobs[idx][1];
            int currJobProfit = jobs[idx][2];

            // Find next compatible job

            // while(nextIdx < n &&
            //       jobs[nextIdx][0] < currJobEnd) {
            //     nextIdx++;
            // }

            //binary search to find the next job
            int nextIdx = findNextJob(idx + 1, end, currJobEnd, jobs);

            // Include current job
            int incl = currJobProfit + dp[nextIdx];

            // Exclude current job
            int excl = dp[idx + 1];

            dp[idx] = max(incl, excl);
        }

        return dp[0];
    }


    // ---------------------------------------------------------
    // BINARY SEARCH
    // ---------------------------------------------------------

    // Find first job whose start time >= curJobEnd
    int findNextJob(int start, int end, int curJobEnd,
                    vector<vector<int>> &jobs) {

        int ans = jobs.size();

        while(start <= end) {

            int mid = start + (end - start) / 2;

            if(jobs[mid][0] >= curJobEnd) {
                ans = mid;
                end = mid - 1;
            }
            else {
                start = mid + 1;
            }
        }

        return ans;
    }


    // ---------------------------------------------------------
    // MEMOIZATION - O(n log n)
    // ---------------------------------------------------------

    int solveMem(int idx,
                 vector<vector<int>> &jobs,
                 vector<int> &dp) {

        if(idx >= jobs.size())
            return 0;

        if(dp[idx] != -1)
            return dp[idx];

        int currJobEnd = jobs[idx][1];
        int currJobProfit = jobs[idx][2];

        // Find next compatible job using binary search
        int nextIdx = findNextJob(
            idx + 1,
            jobs.size() - 1,
            currJobEnd,
            jobs
        );

        // Include current job
        int incl = currJobProfit +
                   solveMem(nextIdx, jobs, dp);

        // Exclude current job
        int excl = solveMem(idx + 1, jobs, dp);

        return dp[idx] = max(incl, excl);
    }


    // ---------------------------------------------------------
    // RECURSION - O(2^n)
    // ---------------------------------------------------------

    int solveRec(int idx,
                 int prevJobEnd,
                 vector<vector<int>> &jobs) {

        if(idx >= jobs.size())
            return 0;

        int incl = 0;

        int currJobStart = jobs[idx][0];
        int currJobEnd = jobs[idx][1];
        int currJobProfit = jobs[idx][2];

        // Schedule current job if it doesn't overlap
        if(prevJobEnd == -1 ||
           prevJobEnd <= currJobStart) {

            incl = currJobProfit +
                   solveRec(idx + 1,
                            currJobEnd,
                            jobs);
        }

        // Don't schedule current job
        int excl = solveRec(idx + 1,
                            prevJobEnd,
                            jobs);

        return max(incl, excl);
    }
};
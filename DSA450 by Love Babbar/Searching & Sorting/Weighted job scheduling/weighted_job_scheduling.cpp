#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    int maxProfit(vector<vector<int>> &jobs) {
        // //sort the jobs first, in order of starting time
        // sort(jobs.begin(), jobs.end());

        // int n = jobs.size();
        // //dp[idx] = max profit from scheduling from this index
        // vector<int> dp(n, -1);

        // start from first job, schedule it or not schedule it, and update profit as required
        return solveTab(jobs);
    }

    int solveTab(vector<vector<int>> &jobs) {

        int n = jobs.size();

        sort(jobs.begin(), jobs.end());

        vector<int> dp(n + 1, 0);

        for(int idx = n - 1; idx >= 0; idx--) {

            int currJobStart = jobs[idx][0];
            int currJobEnd = jobs[idx][1];
            int currJobProfit = jobs[idx][2];
            
            //here we dont have access to the last job's index, so we must go and find out the next job manually
            //(find the first later job, by sorted start time, that starts at or after this job ends)
            int nextIdx = idx + 1;

            while(nextIdx < n && jobs[nextIdx][0] < currJobEnd)
                nextIdx++;

            int incl = currJobProfit + dp[nextIdx];
            int excl = dp[idx + 1];

            dp[idx] = max(incl, excl);
        }

        return dp[0];
    }
    
    //further optimise using binary search: same "first job starting >= curJobEnd" search as the
    //linear scan in solveTab, but O(log n) instead of O(n) — since jobs[] is sorted by start time,
    //this is a standard lower-bound binary search. (Not currently wired into solveTab, which still
    //uses the linear scan; kept here as the optimized alternative.)
    int findNextJob(int start, int end, int curJobEnd, vector<vector<int>> &jobs) {
        while(start <= end) {
            int mid = start + (end - start) / 2;
            if(jobs[mid][0] < curJobEnd)
                start = mid + 1;
            else
                end = mid - 1;
        }

        return start;
    }

    // NOTE: the real recursive state here is (idx, prevJobEnd) — the result at a given idx genuinely
    // depends on prevJobEnd (a job may be schedulable under one prevJobEnd but not another). Caching
    // only by idx (as a plain vector<int> dp) is WRONG: dp[idx] gets stamped with whichever
    // prevJobEnd happens to reach idx FIRST, and every later call at the same idx with a *different*
    // prevJobEnd wrongly reuses that stale value. Confirmed via randomized testing against the
    // unmemoized recursion: jobs=[[2,10,38],[9,13,42],[9,18,17]] gives the correct answer 42, but a
    // idx-only-keyed version returns 38. Fixed by keying the memo on the (idx, prevJobEnd) pair.
    int solveMem(int idx, int prevJobEnd, vector<vector<int>> &jobs, map<pair<int,int>, int> &dp) {
        if(idx >= jobs.size())
            return 0;

        auto key = make_pair(idx, prevJobEnd);
        if(dp.find(key) != dp.end())
            return dp[key];

        int incl = 0;
        int currJobStart = jobs[idx][0];
        int currJobEnd = jobs[idx][1];
        int currJobProfit = jobs[idx][2];

        //schedule current job if first job, or non overlapping with last one
        if(prevJobEnd == -1 || prevJobEnd <= currJobStart)
            incl = currJobProfit + solveMem(idx + 1, currJobEnd, jobs, dp);

        //or, dont schedule current job, try later
        int excl = solveMem(idx + 1, prevJobEnd, jobs, dp);

        //return max profit from both recursive calls
        return dp[key] = max(incl, excl);
    }

    int solveRec(int idx, int prevJobEnd, vector<vector<int>> &jobs) {
        if(idx >= jobs.size())
            return 0;

        int incl = 0;
        int currJobStart = jobs[idx][0];
        int currJobEnd = jobs[idx][1];
        int currJobProfit = jobs[idx][2];

        //schedule current job if first job, or non overlapping with last one
        if(prevJobEnd == -1 || prevJobEnd <= currJobStart)
            incl = currJobProfit + solveRec(idx + 1, currJobEnd, jobs);

        //or, dont schedule current job, try later
        int excl = solveRec(idx + 1, prevJobEnd, jobs);

        //return max profit from both recursive calls
        return max(incl, excl);
    }
};

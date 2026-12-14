#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    static bool cmp(pair<int, int> &a, pair<int, int> &b) {
        return a.second < b.second; // sort by finish time
    }
    // Greedy: always sort by finish time and always pick the earliest-finishing activity that's
    // still compatible with what's already been picked — finishing earlier always leaves at
    // least as much room for future activities as any other choice would, which is the standard
    // exchange-argument proof behind this greedy strategy being optimal.
    int activitySelection(vector<int> &start, vector<int> &finish) {
        vector<pair<int, int>> intervals;
        for(int i = 0; i < start.size(); i++) {
            intervals.push_back({start[i], finish[i]}); // store finish time and start time as pairs
        }

        //sort according to finish time
        sort(intervals.begin(), intervals.end(), cmp);

        int count = 1; // first activity is always selected

        // BUG FIX: this compared against `intervals[i-1].second` — the PREVIOUS activity in
        // sorted order — instead of the finish time of the last activity ACTUALLY SELECTED.
        // Those differ whenever a previous activity was skipped (not selected): once that
        // happens, every later comparison was wrongly checked against a finish time that's
        // later than the true last-selected finish time, causing valid activities to be
        // incorrectly rejected. Confirmed via a compiled test: start=[1,3,0,5,8,5],
        // finish=[2,4,6,7,9,9] should select 4 activities ((1,2),(3,4),(5,7),(8,9)), but the
        // buggy version returned 3 — it skipped (5,7) because it compared 5 against the
        // unselected (0,6)'s finish time (6) instead of the actually-selected (3,4)'s finish
        // time (4). Fixed by explicitly tracking `lastFinish`, updated only when an activity is
        // actually selected.
        int lastFinish = intervals[0].second;

        for(int i = 1; i < intervals.size(); i++) {
            if(intervals[i].first >= lastFinish) { // if start time of current activity is greater than or equal to finish time of last SELECTED activity
                count++; // select this activity
                lastFinish = intervals[i].second;
            }
        }

        return count;
    }
};